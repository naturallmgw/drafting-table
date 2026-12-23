from svg import Fig
f = Fig(900, 420)
f.text(20, 28, 'A C++ project: the files you edit, and the path from header to running editor', size=15, weight=700, mono=False)
tree = [(0, 'MyGame/', 'a'), (1, 'MyGame.uproject', 'a'), (1, 'Content/', 'b'), (1, 'Source/', 'c'),
        (2, 'MyGame.Target.cs', 'c'), (2, 'MyGameEditor.Target.cs', 'c'), (2, 'MyGame/', 'c'),
        (3, 'MyGame.Build.cs', 'acc'), (3, 'MyGame.h / .cpp', 'c'), (3, 'Public/  Spinner.h', 'c'), (3, 'Private/ Spinner.cpp', 'c'),
        (1, 'Binaries/  Intermediate/', 'mute')]
notes = {1: 'which modules and plugins the project uses', 2: 'assets (.uasset)', 4: 'what to build: game', 5: 'what to build: editor',
         7: 'this module\'s dependencies', 9: 'declarations others include', 10: 'definitions', 11: 'build output: delete, never edit'}
for i, (d, name, col) in enumerate(tree):
    y = 52 + i * 29; x = 24 + d * 22
    if d: f.path(f'M{x - 12} {y - 14} V{y + 9} H{x - 2}', stroke='mute', sw=1.1)
    f.text(x, y + 13, name, size=12, weight=700 if col == 'acc' else 400, fill='acc' if col == 'acc' else 'ink')
    if i in notes: f.text(250, y + 13, notes[i], size=10.5, fill='mute', mono=False)
X = 520
steps = [('Spinner.h', 'UCLASS, UPROPERTY…', 'c'), ('Unreal Header Tool', 'writes Spinner.generated.h', 'acc'),
         ('C++ compiler', 'MSVC or Clang', 'c'), ('UnrealEditor-MyGame.dll', 'your module, loaded by the editor', 'a')]
for i, (t, s, col) in enumerate(steps):
    y = 56 + i * 82
    f.box(X, y, 330, 54, t, col=col, sub=s, size=13)
    if i: f.arrow(X + 165, y - 28, X + 165, y - 2, stroke='ink')
f.note(X + 4, 386, 'Live Coding (Ctrl+Alt+F11) patches', size=13)
f.note(X + 4, 406, 'the .dll while the editor runs', size=13)
f.save('c1-project')
