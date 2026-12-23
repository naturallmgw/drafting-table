from svg import Fig
f = Fig(900, 420)
f.text(20, 28, 'An actor is a bundle of components; children ride on their parents', size=15, weight=700, mono=False)
# component tree
tree = [(0, 'DefaultSceneRoot', 'Scene · root: the actor\'s own transform', 'a'),
        (1, 'Base', 'Static Mesh · SM_LampBase', 'c'),
        (2, 'Pole', 'Static Mesh · rel. Z 20', 'c'),
        (3, 'Head', 'Static Mesh · rel. Z 380', 'c'),
        (4, 'Bulb', 'Point Light · rel. Z −15', 'i'),
        (4, 'Glow', 'Static Mesh · emissive', 'c'),
        (1, 'Trigger', 'Box Collision · near the base', 'g'),
        (1, 'Hum', 'Audio · looping buzz', 'l')]
for i, (d, name, desc, col) in enumerate(tree):
    y = 54 + i * 40; x = 30 + d * 26
    if d: f.path(f'M{x - 14} {y - 20} V{y + 14} H{x}', stroke='mute', sw=1.2)
    f.rect(x, y, 140, 28, fill=col, stroke=col, op=.14, r=3)
    f.text(x + 8, y + 19, name, size=12, weight=700)
    f.text(x + 150, y + 19, desc, size=11, fill='mute', mono=False)
f.text(30, 390, 'Non-scene components (no position) list separately:', size=11.5, fill='mute', mono=False)
f.rect(330, 374, 190, 26, fill='n', stroke='n', op=.14, r=3); f.text(340, 392, 'FlickerComponent', size=12, weight=700)
# local vs world drawing
ox, oy = 610, 330
f.line(ox, oy, ox + 250, oy, stroke='ink', sw=1); f.text(ox + 250, oy + 16, 'world X', size=11, anchor='end', fill='mute')
f.line(ox, oy, ox, oy - 260, stroke='ink', sw=1); f.text(ox + 6, oy - 250, 'world Z', size=11, fill='mute')
# lamp drawn tilted
import math
a = math.radians(18); bx, by = ox + 90, oy
def P(lx, lz): return (bx + lx * math.cos(a) + lz * math.sin(a), by - (-lx * math.sin(a) + lz * math.cos(a)))
x1, y1 = P(0, 0); x2, y2 = P(0, 200)
f.line(x1, y1, x2, y2, stroke='c', sw=5)
hx, hy = P(0, 200); f.circle(hx, hy, 12, fill='i', stroke='i')
lx, ly = P(70, 0); f.arrow(x1, y1, lx, ly, stroke='x', sw=2); f.text(lx + 4, ly + 4, 'local X', size=10.5, fill='x')
uz, vz = P(0, 80); f.arrow(x1, y1, uz, vz, stroke='z', sw=2); f.text(uz - 52, vz, 'local Z', size=10.5, fill='z')
f.dim(ox, oy + 22, bx, oy + 22, 'Location X 90', stroke='mute')
f.note(ox + 112, oy - 180, 'Rotation: pitch 18°', size=14)
f.note(ox + 40, oy - 284, 'Bulb: relative Z 380 (local), world position follows the tilt', size=13, fill='mute')
f.save('a3-components')
