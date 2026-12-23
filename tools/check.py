#!/usr/bin/env python3
"""Check every lesson.

  python3 tools/check.py                 # all lessons
  python3 tools/check.py health-damage   # only these slugs

For each lesson it compiles all <Code> blocks that hold a .h or .cpp file together with g++
(C++20, warnings as errors, syntax and types only) against tools/stubs/UE.h, a hand-written model
of the parts of the Unreal Engine API the lessons use. It is NOT the real engine: it catches typos,
wrong types, missing includes of our own files and misuse of the API as modelled, not engine bugs.
To stand in for the Unreal Header Tool it also rewrites each GENERATED_BODY() to declare Super,
ThisClass and StaticClass, and adds the Execute_ functions UHT writes for interface events.
<Code check="skip"> is left out. It also checks that every <Fig name> exists, every <Quiz>
answer index is in range, every <BP> parses, and every video id is in src/data/videos.js.
"""
import re, subprocess, sys, tempfile, pathlib, shutil
ROOT = pathlib.Path(__file__).resolve().parent.parent
LES, FIGS = ROOT / 'src/pages/lessons', ROOT / 'src/figs'
STUBS = ROOT / 'tools/stubs'
CODE = re.compile(r'<Code\b([^>]*)>(.*?)</Code>', re.S)
FENCE = re.compile(r'```cpp[^\n]*\n(.*?)\n```', re.S)
VIDEOS = set(re.findall(r"^\s*['\"]?([\w-]{11})['\"]?\s*:", (ROOT / 'src/data/videos.js').read_text(), re.M))
WORK = pathlib.Path(tempfile.gettempdir()) / 'dt-check'
FLAGS = ['g++', '-std=c++20', '-fsyntax-only', '-Wall', '-Wextra', '-Werror', '-Wno-unused-parameter',
         '-Wno-unused-variable', '-Wno-unused-but-set-variable', '-Wno-comment', '-Wno-missing-field-initializers', '-I']

def fm_list(fm, key):
    m = re.search(rf'^{key}:\s*\n((?:[ \t]+-.*\n?)+)', fm, re.M)
    return re.findall(r'-\s*"?([\w-]+)"?', m.group(1)) if m else []

def codes_of(src):
    """(file name, [fence bodies]) of every checked <Code> block holding C++."""
    out = []
    for m in CODE.finditer(src):
        props = dict(re.findall(r'(\w+)="([^"]*)"', m.group(1)))
        if props.get('check') == 'skip': continue
        name = props.get('file', '')
        if not name.endswith(('.h', '.cpp')): continue
        out.append((name, FENCE.findall(m.group(2))))
    return out

CLS = re.compile(r'\b(class|struct)\s+(?:\w+_API\s+)?(\w+)(?:\s+final)?\s*(?::\s*public\s+([\w:<>]+)[^{]*)?\{')

def uht(code):
    """Stand in for the Unreal Header Tool: give each GENERATED_BODY() what UHT would declare."""
    out, pos = [], 0
    for m in CLS.finditer(code):
        gb = code.find('GENERATED_BODY()', m.end())
        nxt = CLS.search(code, m.end())
        if gb < 0 or (nxt and nxt.start() < gb): continue
        kind, name, base = m.group(1), m.group(2), m.group(3)
        body_end = code.find('\n};', gb)
        body = code[gb:body_end if body_end > 0 else len(code)]
        extra = ''
        if name.startswith('I') and not base:   # an interface: UHT adds static Execute_ functions
            for fm in re.finditer(r'UFUNCTION\(([^)]*)\)\s*([\w:<>\*& ]+?)\s+(\w+)\s*\(([^)]*)\)(\s*const)?', body):
                if 'BlueprintNativeEvent' in fm.group(1) or 'BlueprintImplementableEvent' in fm.group(1):
                    params = fm.group(4).strip()
                    extra += f' static {fm.group(2).strip()} Execute_{fm.group(3)}(const UObject* O{", " + params if params else ""});'
                    if 'BlueprintNativeEvent' in fm.group(1):
                        extra += f' virtual {fm.group(2).strip()} {fm.group(3)}_Implementation({params}){fm.group(5) or ""};'
        # RPCs: UHT declares Name_Implementation (and Name_Validate with WithValidation) for us.
        for fm in re.finditer(r'UFUNCTION\(([^)]*)\)\s*([\w:<>\*& ]+?)\s+(\w+)\s*\(([^)]*)\)', body):
            spec = fm.group(1)
            if re.search(r'\b(Server|Client|NetMulticast)\b', spec):
                params = fm.group(4).strip()
                extra += f' virtual {fm.group(2).strip()} {fm.group(3)}_Implementation({params});'
                if 'WithValidation' in spec:
                    extra += f' virtual bool {fm.group(3)}_Validate({params});'
        sup = f'using Super = {base}; ' if base else ''
        rep = f'public: {sup}using ThisClass = {name}; static UClass* StaticClass(); static UScriptStruct* StaticStruct();{extra} '
        rep += 'private: ' if kind == 'class' else ''
        out.append(code[pos:gb]); out.append(rep); pos = gb + len('GENERATED_BODY()')
    out.append(code[pos:])
    return ''.join(out)

def includes(code, own):
    def rep(m):
        inc = m.group(1)
        base = inc.split('/')[-1]
        if base.endswith('.generated.h'): return '// (generated header)'
        if base in own: return f'#include "{base}"'
        return '#include "UE.h"'
    return re.sub(r'^\s*#include\s+"([^"]+)"', rep, code, flags=re.M)

def compile_set(files, errs, label=''):
    if WORK.exists(): shutil.rmtree(WORK)
    WORK.mkdir(parents=True)
    own = set(files)
    for name, code in files.items():
        (WORK / name).write_text(includes(uht(code), own))
    units = [n for n in files if n.endswith('.cpp')]
    for h in files:
        if h.endswith('.h'):
            (WORK / f'_hdr_{h}.cpp').write_text(f'#include "{h}"\n'); units.append(f'_hdr_{h}.cpp')
    for u in units:
        r = subprocess.run(FLAGS + [str(STUBS), u], cwd=WORK, capture_output=True, text=True)
        if r.returncode:
            msg = '\n'.join(l for l in r.stderr.splitlines() if 'error' in l or 'note' not in l)[:3000]
            errs.append(f'{label}{u} does not compile:\n{msg}')

def check(path):
    src, errs = path.read_text(), []
    fm = src.split('---', 2)[1] if src.startswith('---') else ''
    vids = re.findall(r'^video:\s*"?([\w-]+)', fm, re.M) + fm_list(fm, 'more') + re.findall(r'<Video id="([\w-]+)"', src)
    if not re.search(r'^video:', fm, re.M): errs.append('no main video in frontmatter')
    errs += [f'video {v} is not in videos.js' for v in vids if v not in VIDEOS]
    for name in re.findall(r'<Fig name="([^"]+)"', src):
        if not (FIGS / f'{name}.svg').exists(): errs.append(f'missing figure {name}')
    for qm in re.finditer(r'<Quiz q=\{(\[.*?\])\}\s*/>', src, re.S):
        for i, (o, a) in enumerate(re.findall(r'o:\s*\[(.*?)\]\s*,\s*a:\s*(\d+)', qm.group(1), re.S)):
            n = len(re.findall(r"'(?:[^'\\]|\\.)*'|\"(?:[^\"\\]|\\.)*\"", o))
            if int(a) >= n: errs.append(f'quiz question {i + 1}: answer {a} but {n} options')
    if '<Quiz' not in src: errs.append('no quiz')
    for tag in re.finditer(r'<(?:Fig|BP)\b.*?/>', src, re.S):
        if '\\"' in tag.group(0): errs.append('a component attribute contains \\" (MDX cannot escape quotes there; use curly quotes)')
    if src.count('<details>') < 3: errs.append('fewer than 3 exercises with solutions')
    for bp in re.finditer(r'<BP\b(.*?)/>', src, re.S):
        if 'rows={[' not in bp.group(1): errs.append('a <BP> has no rows')
    files = []
    for name, f in codes_of(src):
        if len(f) != 1: errs.append(f'Code {name}: needs exactly one cpp fence'); continue
        files.append((name, f[0]))
    base = {}
    def gather(slug, seen):
        if slug in seen: return
        seen.add(slug)
        other = LES / f'{slug}.mdx'
        if not other.exists(): errs.append(f'buildsOn {slug}: no such lesson'); return
        osrc = other.read_text()
        ofm = osrc.split('---', 2)[1] if osrc.startswith('---') else ''
        for dep in fm_list(ofm, 'buildsOn'): gather(dep, seen)
        for name, f in codes_of(osrc):
            if len(f) == 1: base[name] = f[0]
    seen = set()
    for slug in fm_list(fm, 'buildsOn'): gather(slug, seen)
    final = {}
    for name, code in files: final[name] = code
    if final:
        allf = dict(base); allf.update(final)
        compile_set(allf, errs)
        # earlier versions of a file shown first and finished later: check each in place of the last
        counts = {}
        for name, code in files:
            counts[name] = counts.get(name, 0) + 1
        seen_n = {}
        for name, code in files:
            seen_n[name] = seen_n.get(name, 0) + 1
            if seen_n[name] < counts[name]:
                trial = dict(allf); trial[name] = code
                compile_set(trial, errs, label=f'(earlier copy {seen_n[name]} of {name}) ')
    return errs, len(files)

def main():
    slugs = sys.argv[1:]
    paths = [LES / f'{s}.mdx' for s in slugs] if slugs else sorted(LES.glob('*.mdx'))
    bad = 0
    for p in paths:
        errs, n = check(p)
        if errs:
            bad += 1
            print(f'✗ {p.stem}: {len(errs)} problem(s)')
            for e in errs: print('   ' + e.replace('\n', '\n   '))
        else:
            print(f'✓ {p.stem}: {n} C++ file(s) compile, figures, quiz, exercises and videos fine')
    print(f'{len(paths) - bad} of {len(paths)} lessons pass')
    sys.exit(1 if bad else 0)

if __name__ == '__main__':
    main()
