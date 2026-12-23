from svg import Fig
import math
f = Fig(900, 380)
f.text(20, 28, 'A timeline plays a curve; Lerp turns its 0 → 1 into a position', size=15, weight=700, mono=False)
X0, Y0, W, H = 60, 300, 360, 220
f.line(X0, Y0, X0 + W, Y0, stroke='ink', sw=1); f.line(X0, Y0, X0, Y0 - H, stroke='ink', sw=1)
f.text(X0 + W, Y0 + 18, 'time (s)', size=11, anchor='end', fill='mute'); f.text(X0 - 8, Y0 - H + 6, '1', size=11, anchor='end', fill='mute'); f.text(X0 - 8, Y0 + 4, '0', size=11, anchor='end', fill='mute')
pts = []
for i in range(61):
    t = i / 60; v = t * t * (3 - 2 * t)
    pts.append(f'{X0 + t * W:.1f} {Y0 - v * H:.1f}')
f.path('M' + ' L'.join(pts), stroke='b', sw=2.5)
f.circle(X0, Y0, 5, fill='acc', stroke='acc'); f.circle(X0 + W, Y0 - H, 5, fill='acc', stroke='acc')
f.text(X0 + 10, Y0 - 8, 'key (0, 0)', size=11, fill='acc'); f.text(X0 + W - 6, Y0 - H - 10, 'key (1.2, 1)', size=11, anchor='end', fill='acc')
f.text(X0 + W / 2, Y0 + 34, 'Alpha track, 1.2 s, ease in and out', size=11.5, anchor='middle', fill='mute', mono=False)
f.note(X0 + 70, Y0 - 150, 'Play  →', size=15); f.note(X0 + 200, Y0 - 60, '←  Reverse', size=15)
# door drawing
bx = 520
f.rect(bx, 90, 340, 200, stroke='line', r=2)
f.rect(bx + 10, 100, 150, 180, fill='a', stroke='a', op=.12, r=2, dash='5 4'); f.text(bx + 85, 196, 'closed', size=11, anchor='middle', fill='mute')
f.rect(bx + 180, 100, 150, 180, fill='a', stroke='a', op=.3, r=2); f.text(bx + 255, 196, 'open', size=11, anchor='middle')
f.dim(bx + 10, 312, bx + 180, 312, 'Lerp(Closed, Open, Alpha): 0 → 170 cm', stroke='mute')
f.note(520, 70, 'Set Relative Location every Update', size=15, fill='ink')
f.text(520, 350, 'Update fires every frame while playing; Finished fires once at the end.', size=12, fill='mute', mono=False)
f.save('b4-timeline')
