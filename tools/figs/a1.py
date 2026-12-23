from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'Inside a project folder: what you keep, and what Unreal rebuilds', size=15, weight=700, mono=False)
rows = [
    ('MyGame.uproject', 'the project file: engine version, modules, plugins. Double-click to open', 'keep', 'a'),
    ('Config/', 'DefaultEngine.ini, DefaultGame.ini, DefaultInput.ini: your project settings', 'keep', 'a'),
    ('Content/', 'every asset: levels (.umap), meshes, materials, Blueprints (.uasset)', 'keep (LFS)', 'a'),
    ('Source/', 'your C++ (only once you add a C++ class): MyGame.Build.cs and .h/.cpp files', 'keep', 'a'),
    ('Plugins/', 'project plugins, if any', 'keep', 'a'),
    ('Binaries/', 'compiled code: the DLLs Unreal builds from Source/', 'ignore', 'bad'),
    ('Intermediate/', 'temporary build files and generated code', 'ignore', 'bad'),
    ('Saved/', 'logs, autosaves, crash reports, local editor settings', 'ignore', 'bad'),
    ('DerivedDataCache/', 'compiled shaders and cooked data, rebuilt on demand', 'ignore', 'bad'),
]
for i, (name, desc, verdict, col) in enumerate(rows):
    y = 52 + i * 36
    f.rect(20, y, 200, 28, fill=col, stroke=col, op=.12, r=3)
    f.text(32, y + 19, name, size=12.5, weight=700)
    f.text(236, y + 19, desc, size=12, fill='mute', mono=False)
    f.text(880, y + 19, verdict, size=12, anchor='end', fill='ok' if col == 'a' else 'bad', weight=700)
f.line(20, 383, 880, 383, dash='4 4')
f.note(20, 398, 'Rule of thumb: if Unreal can rebuild it, keep it out of Git. Big binary files in Content/ go through Git LFS.', size=14)
f.save('a1-project')
