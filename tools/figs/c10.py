from svg import Fig
f = Fig(900, 320)
f.text(20, 28, 'Heavy work goes to worker threads; only the game thread touches actors and UObjects', size=15, weight=700, mono=False)
rows = [('Game thread', 70, 'c'), ('Worker 1', 140, 'i'), ('Worker 2', 190, 'i')]
for name, y, col in rows:
    f.text(130, y + 18, name, size=12, anchor='end', weight=700)
    f.line(140, y + 14, 860, y + 14, stroke='line', dash='3 4')
for i in range(8):
    x = 150 + i * 88
    f.rect(x, 74, 80, 22, fill='c', stroke='c', op=.3, r=3)
    f.text(x + 40, 89, f'frame {i+1}', size=9.5, anchor='middle')
f.rect(240, 144, 300, 22, fill='i', stroke='i', op=.3, r=3); f.text(390, 159, 'scan half the level', size=10, anchor='middle')
f.rect(240, 194, 260, 22, fill='i', stroke='i', op=.3, r=3); f.text(370, 209, 'scan the other half', size=10, anchor='middle')
f.arrow(200, 96, 238, 142, stroke='acc'); f.text(170, 128, 'start', size=10, fill='acc')
f.arrow(540, 144, 590, 98, stroke='ok'); f.text(580, 128, 'AsyncTask(GameThread)', size=10, fill='ok')
f.lines(40, 260, ['The frames keep coming while the workers run: no hitch. Results come back to the game thread, which', 'is the only place that may spawn, move or change actors.'], size=12, mono=False)
f.save('c10-async')
