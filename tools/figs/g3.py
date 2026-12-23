from svg import Fig
import math
f = Fig(900, 380)
f.text(20, 28, 'First person: the camera is the head, arms ride on the camera', size=15, weight=700, mono=False)
f.rect(60, 70, 70, 260, fill='b', stroke='b', op=.12, r=35); f.text(95, 350, 'Capsule', size=11, anchor='middle', fill='mute')
f.rect(70, 82, 50, 26, fill='i', stroke='i', op=.5, r=4); f.text(140, 100, 'FirstPersonCamera  (BaseEyeHeight ≈ 64 cm)', size=11.5)
f.path('M120 100 L220 120 L250 160', stroke='n', sw=8); f.text(260, 166, 'Arms mesh: child of the camera,', size=11.5); f.text(260, 184, 'Only Owner See', size=11.5)
f.text(140, 240, 'Body mesh: Owner No See (shadows still cast)', size=11.5, fill='mute')
X0, Y0 = 560, 250
f.line(X0, Y0, X0 + 300, Y0, stroke='mute', sw=1); f.text(X0 + 300, Y0 + 16, 'time while walking', size=10.5, anchor='end', fill='mute')
pts = [f'{X0 + i:.0f} {Y0 - 60 - 22 * math.sin(i / 300 * 4 * math.pi):.1f}' for i in range(0, 301, 4)]
f.path('M' + ' L'.join(pts), stroke='acc', sw=2.2)
pts = [f'{X0 + i:.0f} {Y0 - 150 - 12 * math.sin(i / 300 * 2 * math.pi):.1f}' for i in range(0, 301, 4)]
f.path('M' + ' L'.join(pts), stroke='g', sw=2.2)
f.text(X0, Y0 - 98, 'camera Z: twice per cycle (each step)', size=11, fill='acc'); f.text(X0, Y0 - 176, 'camera Y (sway): once per cycle', size=11, fill='g')
f.note(X0, 300, 'scale both by speed ÷ max speed', size=14)
f.save('g3-firstperson')
