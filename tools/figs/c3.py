from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'An actor\'s life in C++: what runs when', size=15, weight=700, mono=False)
st = [('Constructor', 'components, defaults', 'c', 'also runs once for the class default object'),
      ('PostInitializeComponents', 'components ready', 'c', ''),
      ('BeginPlay', 'start timers, find others', 'g', 'world is running'),
      ('Tick(DeltaSeconds)', 'every frame, if enabled', 'g', 'off unless bCanEverTick'),
      ('EndPlay(Reason)', 'clean up, unbind', 'i', 'Destroyed, level unloaded, quit'),
      ('garbage collected', 'memory freed later', 'mute', '')]
for i, (t, s, col, n) in enumerate(st):
    x = 24 + i * 146
    f.box(x, 70, 134, 64, t, col=col, sub=s, size=11.5)
    if i: f.arrow(x - 12, 102, x - 1, 102, stroke='ink')
    if n: f.lines(x, 158, [n[:24], n[24:]], size=10, fill='mute', mono=False)
f.path('M470 70 C470 40, 610 40, 610 66', stroke='acc', sw=1.6, arrow=True)
f.note(492, 44, 'loops each frame', size=13)
f.text(24, 232, 'CreateDefaultSubobject builds the tree once, in the constructor:', size=12.5, fill='ink', mono=False)
rows = [(0, 'Root   USceneComponent', 'a'), (1, 'Base   UStaticMeshComponent', 'c'), (1, 'Spawn  UArrowComponent', 'g'), (1, 'Spinner  URotatorComponent (ours, no transform)', 'n')]
for i, (d, t, col) in enumerate(rows):
    x = 40 + d * 28; y = 248 + i * 30
    if d: f.path(f'M{x - 14} {y - 10} V{y + 12} H{x - 2}', stroke='mute', sw=1.1)
    f.rect(x, y, 330 if d else 240, 24, fill=col, stroke=col, op=.14, r=3); f.text(x + 8, y + 16, t, size=11.5)
f.note(520, 290, 'SpawnActor<T>  →  constructor … BeginPlay', size=14)
f.note(520, 316, 'Destroy()  →  EndPlay … gone', size=14)
f.save('c3-lifecycle')
