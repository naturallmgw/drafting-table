from svg import Fig
f = Fig(900, 340)
f.text(20, 28, 'A Level Sequence: tracks of keys on a timeline, cut between cameras', size=15, weight=700, mono=False)
X0, W = 200, 640
for i in range(0, 21, 5):
    x = X0 + W * i / 20
    f.line(x, 56, x, 300, stroke='line', dash='2 4'); f.text(x, 52, f'{i}s', size=10, anchor='middle', fill='mute')
tracks = [('Camera Cuts', [(0, 8, 'Cam_Wide'), (8, 15, 'Cam_Close'), (15, 20, 'Cam_Player')], 'i'), ('Cam_Wide transform', [(0, 8, '')], 'c'), ('Guard: animation', [(2, 12, 'Walk, Wave')], 'g'), ('Gate: location', [(10, 14, 'opens')], 'c'), ('Audio', [(0, 20, 'music')], 'n'), ('Events', [(19.5, 20, '')], 'bad')]
for j, (name, segs, col) in enumerate(tracks):
    y = 70 + j * 38
    f.text(20, y + 20, name, size=11)
    for a, b, lab in segs:
        f.rect(X0 + W * a / 20, y + 4, max(6, W * (b - a) / 20), 26, fill=col, stroke=col, op=.3, r=4)
        if lab: f.text(X0 + W * a / 20 + 8, y + 22, lab, size=10.5)
f.text(X0 + W - 6, 70 + 5 * 38 + 22, 'hand over', size=10.5, anchor='end', fill='bad')
f.note(20, 320, 'the last cut blends into the player camera, then gameplay starts', size=13)
f.save('l6-sequencer')
