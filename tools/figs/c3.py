from svg import Fig
f = Fig(900, 390)
f.text(20, 28, 'An actor\'s life in C++: what runs when', size=15, weight=700, mono=False)
st = [(['Constructor'], 'components, defaults', 'c', ['also runs once for the', 'class default object']),
      (['PostInitialize-', 'Components'], 'components ready', 'c', []),
      (['BeginPlay'], 'timers, find others', 'g', ['world is running']),
      (['Tick'], 'every frame', 'g', ['off unless', 'bCanEverTick']),
      (['EndPlay'], 'clean up, unbind', 'i', ['destroyed, level', 'unloaded, or quit']),
      (['garbage', 'collected'], 'memory freed later', 'mute', [])]
for i, (t, s, col, n) in enumerate(st):
    x = 22 + i * 146
    f.rect(x, 64, 134, 76, fill=col, stroke=col, op=.14)
    for j, line in enumerate(t):
        f.text(x + 67, 90 + j * 16 - (8 if len(t) > 1 else 0), line, size=12, anchor='middle', weight=700)
    f.text(x + 67, 126, s, size=9.5, anchor='middle', fill='mute')
    if i: f.arrow(x - 12, 102, x - 1, 102, stroke='ink')
    f.lines(x, 162, n, size=10.5, fill='mute', mono=False)
f.path('M460 64 C460 36, 606 36, 606 60', stroke='acc', sw=1.6, arrow=True)
f.note(478, 40, 'loops each frame', size=13)
f.text(24, 232, 'CreateDefaultSubobject builds the tree once, in the constructor:', size=12.5, fill='ink', mono=False)
rows = [(0, 'Root   USceneComponent', 'a', 240), (1, 'Base   UStaticMeshComponent', 'c', 300), (1, 'Spawn  UArrowComponent', 'g', 300), (1, 'Spin   USpinUpRotator (ours, no transform)', 'n', 380)]
for i, (d, t, col, w) in enumerate(rows):
    x = 40 + d * 28; y = 248 + i * 30
    if d: f.path(f'M{x - 14} {y - 10} V{y + 12} H{x - 2}', stroke='mute', sw=1.1)
    f.rect(x, y, w, 24, fill=col, stroke=col, op=.14, r=3); f.text(x + 8, y + 16, t, size=11.5)
f.note(500, 290, 'SpawnActor<T>  →  constructor … BeginPlay', size=14)
f.note(500, 316, 'Destroy()  →  EndPlay … gone', size=14)
f.save('c3-lifecycle')
