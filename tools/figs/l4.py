from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'PCG: sample the landscape, filter the points, spawn meshes', size=15, weight=700, mono=False)
steps = [('Landscape', 'g'), ('Surface Sampler', 'c'), ('Density Filter', 'c'), ('Slope Filter', 'c'), ('Transform Points', 'c'), ('Mesh Spawner', 'i')]
for i, (t, col) in enumerate(steps):
    x = 30 + i * 145
    f.box(x, 70, 130, 54, t, col=col, size=10.5)
    if i: f.arrow(x - 15, 97, x - 2, 97, stroke='ink')
import random
random.seed(3)
f.path('M40 300 C200 230, 380 320, 520 250 S760 220, 860 300', stroke='line', sw=2)
for _ in range(60):
    x = random.uniform(50, 850)
    y = 300 - 40 * random.random() - (40 if 450 < x < 650 else 0)
    if 490 < x < 640: continue
    f.circle(x, y - 10, 3 if random.random() < .7 else 6, fill='ok' if random.random() < .7 else 'g', stroke='ok')
f.text(565, 236, 'too steep:', size=10.5, fill='mute', anchor='middle'); f.text(565, 250, 'filtered', size=10.5, fill='mute', anchor='middle')
f.note(40, 170, 'change a slider and the whole valley re-scatters in a second', size=13)
f.save('l4-pcg')
