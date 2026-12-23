from svg import Fig
f = Fig(900, 420)
f.text(20, 28, 'Plan of the puzzle room (1 square = 1 m)', size=15, weight=700, mono=False)
X0, Y0, S = 40, 50, 32
for i in range(19): f.line(X0 + i * S, Y0, X0 + i * S, Y0 + 10 * S, stroke='line', sw=.5)
for j in range(11): f.line(X0, Y0 + j * S, X0 + 18 * S, Y0 + j * S, stroke='line', sw=.5)
f.rect(X0, Y0, 18 * S, 10 * S, stroke='ink', sw=3, r=0)
f.line(X0 + 9 * S, Y0, X0 + 9 * S, Y0 + 4 * S, stroke='ink', sw=3); f.line(X0 + 9 * S, Y0 + 6 * S, X0 + 9 * S, Y0 + 10 * S, stroke='ink', sw=3)
f.rect(X0 + 9 * S - 5, Y0 + 4 * S, 10, 2 * S, fill='g', stroke='g', op=.5, r=0); f.text(X0 + 9 * S + 10, Y0 + 5 * S + 4, 'locked door (key)', size=11, fill='g')
f.rect(X0 + 18 * S - 5, Y0 + 4 * S, 10, 2 * S, fill='acc', stroke='acc', op=.5, r=0); f.text(X0 + 18 * S - 12, Y0 + 3.6 * S, 'exit (levers)', size=11, anchor='end', fill='acc')
for k, (px, py) in enumerate([(2, 2), (2, 7), (6, 4.5)]):
    f.rect(X0 + px * S, Y0 + py * S, S, S, fill='b', stroke='b', op=.35, r=2); f.text(X0 + px * S + S / 2, Y0 + py * S + 21, f'P{k + 1}', size=11, anchor='middle', weight=700)
f.rect(X0 + 1 * S, Y0 + 4.5 * S, S, S, fill='c', stroke='c', op=.35, r=2); f.text(X0 + 1.5 * S, Y0 + 5 * S + 5, 'crate', size=9.5, anchor='middle')
f.circle(X0 + 7.5 * S, Y0 + 1.5 * S, 10, fill='i', stroke='i'); f.text(X0 + 7.5 * S, Y0 + 2.6 * S, 'key (cage)', size=10.5, anchor='middle', fill='i')
for k, (lx, ly) in enumerate([(11, 1), (14, 1), (16.5, 8.5)]):
    f.rect(X0 + lx * S, Y0 + ly * S, 14, 26, fill='n', stroke='n', op=.5, r=2); f.text(X0 + lx * S + 7, Y0 + ly * S - 6, f'L{k + 1}', size=11, anchor='middle', weight=700)
f.circle(X0 + 13 * S, Y0 + 6 * S, 18, stroke='mute'); f.text(X0 + 13 * S, Y0 + 6 * S + 4, 'mural', size=10, anchor='middle', fill='mute')
f.circle(X0 + 4 * S, Y0 + 9 * S, 6, fill='a', stroke='a'); f.text(X0 + 4 * S + 10, Y0 + 9 * S + 4, 'start', size=11, fill='a')
f.dim(X0, Y0 + 10 * S + 18, X0 + 18 * S, Y0 + 10 * S + 18, '18 m', stroke='mute')
f.dim(X0 + 18 * S + 18, Y0, X0 + 18 * S + 18, Y0 + 10 * S, '10 m', stroke='mute', off=-4)
nx = X0 + 18 * S + 50
steps = ['1. Hold P1, P2 and P3 down at once', '   (stand on one, push the crate', '   onto one, a statue on the third)', '2. The cage lifts: take the key', '3. The key opens the locked door', '4. The mural shows an order: L2, L3, L1', '5. Pull the levers in that order', '6. The exit opens; the room saves', '   that it was solved']
f.lines(nx, Y0 + 14, steps, size=11.5, gap=19)
f.note(nx, Y0 + 210, 'Each step only needs one', size=14); f.note(nx, Y0 + 230, 'Blueprint to talk to another', size=14); f.note(nx, Y0 + 250, 'through an interface or', size=14); f.note(nx, Y0 + 270, 'a dispatcher (lesson 2-3).', size=14)
f.save('b6-plan')
