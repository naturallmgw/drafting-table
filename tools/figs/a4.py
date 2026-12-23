from svg import Fig
f = Fig(900, 330)
f.text(20, 28, 'From blockout to dressed level: three passes over the same layout', size=15, weight=700, mono=False)
stages = [('1  BLOCKOUT', 'grey boxes on a 50 cm grid', ['Modeling Mode, Cube Grid', 'scale and timing only', 'play it constantly'], 'a'),
          ('2  KIT', 'modular pieces replace boxes', ['walls 400 × 300 cm', 'floors 400 × 400 cm', 'snap to the same grid'], 'c'),
          ('3  DRESSING', 'props, foliage, decals, light', ['Fab and Megascans assets', 'level instances for repeats', 'collision checked'], 'g')]
for i, (t, sub, items, col) in enumerate(stages):
    x = 20 + i * 295
    f.rect(x, 50, 270, 200, fill=col, stroke=col, op=.08, r=3)
    f.text(x + 14, 76, t, size=15, weight=700)
    f.text(x + 14, 96, sub, size=11.5, fill='mute', mono=False)
    # little plan drawing
    for gx in range(6):
        f.line(x + 14 + gx * 40, 112, x + 14 + gx * 40, 190, stroke='line', sw=.6)
    for gy in range(3):
        f.line(x + 14, 112 + gy * 39, x + 214, 112 + gy * 39, stroke='line', sw=.6)
    if i == 0:
        f.rect(x + 14, 112, 80, 78, fill='a', stroke='ink', op=.25, r=0); f.rect(x + 134, 151, 80, 39, fill='a', stroke='ink', op=.25, r=0)
    if i == 1:
        for k in range(5): f.rect(x + 14 + k * 40, 112, 40, 10, fill='c', stroke='ink', op=.4, r=0)
        f.rect(x + 14, 122, 10, 68, fill='c', stroke='ink', op=.4, r=0); f.rect(x + 134, 151, 80, 39, fill='c', stroke='ink', op=.25, r=0)
    if i == 2:
        for k in range(5): f.rect(x + 14 + k * 40, 112, 40, 10, fill='c', stroke='ink', op=.4, r=0)
        for (cx, cy) in [(70, 150), (110, 170), (180, 135)]: f.circle(x + cx, cy, 8, fill='g', stroke='g')
        f.rect(x + 134, 151, 80, 39, fill='c', stroke='ink', op=.25, r=0)
    for k, it in enumerate(items): f.text(x + 14, 210 + k * 16, '· ' + it, size=11, fill='mute', mono=False)
    if i < 2: f.arrow(x + 272, 150, x + 293, 150, stroke='acc', sw=2)
f.note(20, 290, 'Change the layout only while it is grey. Once art goes on, moving a wall means redoing everything around it.', size=15)
f.note(20, 314, 'Pick one grid (50 or 100 cm) and one kit size on day one, and never break them.', size=15, fill='mute')
f.save('a4-passes')
