from svg import Fig
import math
f = Fig(900, 380)
f.text(20, 28, 'Motion Matching: every frame, find the pose whose future looks most like yours', size=15, weight=700, mono=False)
f.circle(140, 260, 8, fill='b', stroke='b')
pts = [f'{140 + t * 60:.1f} {260 - 40 * math.sin(t / 2.2):.1f}' for t in [i / 10 for i in range(0, 41)]]
f.path('M' + ' L'.join(pts), stroke='acc', sw=2.2, dash='6 4'); f.text(150, 300, 'wanted trajectory (from input)', size=11, fill='acc', mono=False)
f.box(440, 60, 420, 220, '', col='n', fill_op=.05); f.text(456, 84, 'Pose Search Database: thousands of frames', size=12.5, weight=700)
cands = [(0.82, 'Jog_Fwd frame 412'), (0.21, 'Jog_Turn_L45 frame 37'), (0.57, 'Walk_Start frame 9'), (0.94, 'Idle frame 120')]
for i, (cost, n) in enumerate(cands):
    y = 110 + i * 40
    f.text(456, y + 14, n, size=11.5); f.rect(680, y, 160 * (1 - cost) + 10, 20, fill='ok' if i == 1 else 'mute', stroke='ok' if i == 1 else 'mute', op=.4, r=3)
    f.text(850, y + 14, f'{cost:.2f}', size=10.5, anchor='end', fill='mute')
f.text(680, 102, 'cost (lower is better)', size=10, fill='mute')
f.note(456, 300, 'schema channels compared: trajectory, foot positions, velocity', size=13)
f.note(456, 322, 'pick the cheapest frame, blend to it, repeat', size=13)
f.save('n5-motionmatching')
