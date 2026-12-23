from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Niagara: a system holds emitters; each emitter runs stages of modules', size=15, weight=700, mono=False)
f.box(40, 60, 820, 40, 'NS_Campfire (system)   user parameters: Intensity, Colour', col='i', size=12)
for i, (t, mods) in enumerate([('Flames (sprites, GPU)', ['Spawn Rate × Intensity', 'Initialize: size, life', 'Curl noise force', 'Colour over life']), ('Sparks (sprites, CPU)', ['Spawn Burst', 'Add Velocity in cone', 'Gravity, drag', 'Collision: bounce']), ('Smoke (sprites)', ['Spawn Rate', 'Grow over life', 'Wind', 'Fade over life'])]):
    x = 40 + i * 280
    f.box(x, 120, 260, 40, t, col='c', size=12)
    for j, m in enumerate(mods):
        y = 172 + j * 34
        f.rect(x + 10, y, 240, 28, fill='g', stroke='g', op=.15, r=4); f.text(x + 20, y + 18, m, size=10.5)
f.text(40, 330, 'Emitter Spawn → Emitter Update → Particle Spawn → Particle Update → Render', size=11.5, fill='mute')
f.note(40, 360, 'gameplay sets user parameters; designers tune the modules', size=13)
f.save('l5-niagara')
