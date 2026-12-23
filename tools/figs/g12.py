from svg import Fig
f = Fig(900, 340)
f.text(20, 28, 'Three kinds of physics play: hold, hinge and break', size=15, weight=700, mono=False)
f.box(30, 60, 260, 230, '', col='c', fill_op=.05); f.text(160, 84, 'Physics Handle', size=13, weight=700, anchor='middle')
f.circle(80, 200, 9, fill='acc', stroke='acc'); f.rect(200, 150, 40, 40, fill='n', stroke='n', op=.4, r=4)
f.path('M80 200 C130 180, 170 175, 218 170', stroke='ok', dash='4 3'); f.lines(46, 240, ['a soft spring pulls the box', 'to a point ahead of the camera;', 'release + impulse = throw'], size=10.5)
f.box(320, 60, 260, 230, '', col='c', fill_op=.05); f.text(450, 84, 'Constraints', size=13, weight=700, anchor='middle')
xs = [338 + i * 28 for i in range(8)]
for i, x in enumerate(xs):
    y = 150 + 30 * (1 - ((i - 3.5) / 3.5) ** 2)
    f.rect(x, y, 26, 10, fill='n', stroke='n', op=.5, r=2)
    if i: f.circle(x - 2, y + 5, 3, fill='acc', stroke='acc')
f.lines(336, 240, ['planks joined by constraints with', 'limited swing: a rope bridge.', 'Hinges: one free axis, e.g. a door'], size=10.5)
f.box(610, 60, 260, 230, '', col='c', fill_op=.05); f.text(740, 84, 'Chaos destruction', size=13, weight=700, anchor='middle')
for (x, y, w, h) in [(680, 130, 40, 30), (722, 128, 34, 34), (676, 163, 30, 30), (710, 166, 44, 26)]:
    f.rect(x, y, w, h, fill='i', stroke='i', op=.4, r=2)
f.lines(626, 240, ['Fracture Mode cuts a mesh into a', 'Geometry Collection; strain from', 'hits or fields breaks the bonds'], size=10.5)
f.save('g12-physics')
