from svg import Fig
import math
f = Fig(900, 430)
f.text(20, 28, 'Projectiles travel; explosions fall off with distance', size=15, weight=700, mono=False)
pts = []
for i in range(0, 61):
    t = i / 60 * 1.06; x = 40 + t * 220; y = 300 - (520 * t - 0.5 * 980 * t * t) * 0.32
    pts.append(f'{x:.1f} {y:.1f}')
f.path('M' + ' L'.join(pts), stroke='acc', sw=2.2)
f.circle(40, 300, 6, fill='ink', stroke='ink'); f.text(40, 322, 'launch', size=11, anchor='middle', fill='mute')
f.text(150, 190, 'gravity scale 1, bounciness 0.4', size=11, fill='mute', mono=False)
f.note(300, 296, 'fuse 3 s → boom', size=14)
cx, cy = 680, 240
for r, op in [(150, .06), (100, .1), (50, .2)]:
    f.add(f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="var(--acc)" fill-opacity="{op}" stroke="var(--acc)" stroke-width="1"/>')
f.dim(cx, cy + 160, cx + 50, cy + 160, 'inner 50', stroke='mute'); f.dim(cx, cy + 178, cx + 150, cy + 178, 'outer 150', stroke='mute')
f.text(cx, cy + 4, '100%', size=12, anchor='middle', weight=700)
f.text(cx + 75, cy + 4, '→', size=12, anchor='middle'); f.text(cx + 120, cy - 8, '~50%', size=11, anchor='middle')
f.text(cx + 120, cy + 8, 'at 100 cm', size=10, anchor='middle', fill='mute')
f.text(520, 50, 'ApplyRadialDamageWithFalloff', size=12, weight=700); f.text(520, 68, 'full damage inside, falls to the minimum at the edge', size=11, fill='mute', mono=False)
f.save('g6-explosion')
