from svg import Fig
f = Fig(900, 340)
f.text(20, 28, 'A frame has a budget: 16.6 ms for 60 fps. The slowest thread sets the pace', size=15, weight=700, mono=False)
X0, S = 150, 30   # px per ms
f.line(X0 + 16.6 * S, 52, X0 + 16.6 * S, 230, stroke='acc', dash='5 4'); f.text(X0 + 16.6 * S, 48, '16.6 ms', size=11, anchor='middle', fill='acc')
for i in range(0, 21, 4):
    f.text(X0 + i * S, 248, f'{i}', size=10, anchor='middle', fill='mute')
rows = [('Game', 9.5, 'c', 'gameplay, AI, Tick, physics'), ('Draw', 7.2, 'n', 'render thread: visibility, draw calls'), ('GPU', 19.0, 'i', 'shading, shadows, Lumen, post')]
for k, (name, ms, col, what) in enumerate(rows):
    y = 70 + k * 52
    f.text(X0 - 12, y + 22, name, size=13, anchor='end', weight=700)
    f.rect(X0, y, ms * S, 32, fill=col, stroke=col, op=.35, r=4)
    f.text(X0 + 8, y + 21, f'{ms} ms  {what}', size=11)
f.note(X0 + 19.0 * S + 8, 70 + 2 * 52 + 21, 'bound here', size=12)
f.lines(40, 280, ['stat unit shows these three numbers. The biggest one is your bottleneck: here the GPU, so cutting Tick', 'costs would change nothing. Unreal Insights then shows what inside that thread takes the time.'], size=12, mono=False)
f.save('s1-profiling')
