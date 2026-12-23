from svg import Fig
import math
f = Fig(900, 400)
f.text(20, 28, 'A third-person character: capsule, mesh, spring arm, camera', size=15, weight=700, mono=False)
cx, cy = 200, 300
f.rect(cx - 34, cy - 176, 68, 176, fill='b', stroke='b', op=.12, r=34); f.text(cx, cy + 18, 'Capsule (root)', size=11, anchor='middle', fill='mute')
f.circle(cx, cy - 150, 16, fill='n', stroke='n'); f.rect(cx - 18, cy - 132, 36, 80, fill='n', stroke='n', op=.4, r=8)
f.line(cx - 10, cy - 52, cx - 14, cy, stroke='n', sw=6); f.line(cx + 10, cy - 52, cx + 14, cy, stroke='n', sw=6)
f.text(cx + 44, cy - 100, 'Mesh (skeletal), Z −90, yaw −90', size=11, fill='mute')
ax, ay = cx, cy - 140; bx, by = cx - 150, cy - 210
f.line(ax, ay, bx, by, stroke='acc', sw=2, dash='6 4'); f.text(bx + 30, by - 20, 'Spring arm 400 cm', size=11, fill='acc')
f.rect(bx - 26, by - 16, 40, 30, fill='i', stroke='i', op=.5, r=4); f.text(bx - 6, by - 24, 'Camera', size=11, anchor='middle')
f.line(cx - 60, cy - 20, cx - 60, cy - 120, stroke='mute', sw=1, dash='3 3')
f.note(520, 80, 'Camera follows the controller\'s rotation', size=14, fill='ink')
f.lines(520, 104, ['Spring arm: Use Pawn Control Rotation = on', 'Character: Use Controller Rotation Yaw = off', 'Movement: Orient Rotation to Movement = on'], size=11.5)
f.note(520, 190, 'Move input is turned by the camera\'s yaw:', size=14, fill='ink')
f.lines(520, 214, ['Forward = YawRotation · X axis', 'Right   = YawRotation · Y axis', 'so W always means "away from the camera"'], size=11.5)
f.note(520, 300, 'The body turns toward where it moves,', size=14)
f.note(520, 322, 'not where the camera looks.', size=14)
f.save('g2-character')
