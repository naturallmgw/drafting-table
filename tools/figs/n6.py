from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'Animation, physics, or a blend: three states of a skeletal mesh', size=15, weight=700, mono=False)
for i, (t, s, col, w) in enumerate([('Animated', 'pose comes from the anim graph', 'g', 0), ('Physical animation', 'bodies chase the pose with springs', 'c', 0.5), ('Ragdoll', 'physics only, no pose', 'bad', 1)]):
    x = 30 + i * 290
    f.box(x, 60, 260, 70, t, col=col, sub=s, size=14)
    f.text(x + 130, 156, f'physics blend weight {w}', size=11, anchor='middle', fill='mute')
f.arrow(290, 95, 318, 95, stroke='ink'); f.arrow(580, 95, 608, 95, stroke='ink')
f.text(304, 82, 'hit', size=10.5, anchor='middle', fill='mute'); f.text(594, 82, 'death', size=10.5, anchor='middle', fill='mute')
f.lines(30, 210, ['Physics asset: a capsule or box per bone, joined by constraints with angle limits.', 'Hit reaction: simulate bodies below spine_01, push the hit bone, blend weight back to 0 over 0.3 s.', 'Death: capsule collision off, SetSimulatePhysics(true) on the mesh, keep the last velocity.', 'Get up: record the ragdoll pose, blend from it into a get-up animation (face up or face down).'], size=12, mono=False)
f.save('n6-ragdoll')
