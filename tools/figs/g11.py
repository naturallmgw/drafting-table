from svg import Fig
f = Fig(900, 340)
f.text(20, 28, 'Lock-on: score each enemy by angle from the camera and distance, then keep both in frame', size=15, weight=700, mono=False)
cx, cy = 180, 260
f.circle(cx, cy, 9, fill='acc', stroke='acc'); f.text(cx, cy + 28, 'player', size=11, anchor='middle')
f.line(cx, cy, cx, 60, stroke='mute', dash='4 4'); f.text(cx + 6, 70, 'camera forward', size=10, fill='mute')
for x, y, lab, best in [(190, 110, 'A 4° 15 m  score 0.80', True), (300, 150, 'B 47° 12 m  score 0.33', False), (60, 170, 'C 54° 9 m  score 0.28', False), (420, 230, 'D 80° (outside 60°)', False)]:
    f.circle(x, y, 7, fill='i' if best else 'c', stroke='i' if best else 'c'); f.text(x + 12, y + 4, lab, size=10.5)
f.line(cx, cy, 190, 110, stroke='i', sw=2)
f.lines(520, 80, ['score = 0.7 × (1 − angle / 60°)', '      + 0.3 × (1 − distance / 30 m)', '', 'Toggle: lock the best target', 'Flick the stick left or right:', '  next target on that side (cross product)', 'Lost sight or too far: unlock', '', 'While locked: the controller rotation', 'eases towards the target every frame'], size=11.5, gap=21)
f.save('g11-cameras')
