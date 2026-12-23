from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'StateTree: states with tasks; transitions fire on conditions or events', size=15, weight=700, mono=False)
f.box(40, 60, 820, 290, '', col='n', fill_op=.04)
f.text(56, 84, 'Root   (evaluator: TimeOfDay, Hunger)', size=12, weight=700)
S = [('Sleep', 60, 120, 'hour ≥ 22 or < 6'), ('Eat', 320, 120, 'Hunger > 70'), ('Work', 580, 120, 'otherwise')]
for n, x, y, cond in S:
    f.box(x, y, 220, 60, n, col='c', sub='enter if ' + cond, size=13)
for n, x, y, task in [('Walk to bed', 60, 210, ''), ('Walk to tavern', 320, 210, ''), ('Walk to field', 580, 210, '')]:
    f.rect(x, y, 220, 28, fill='g', stroke='g', op=.15, r=4); f.text(x + 10, y + 18, 'task: ' + n, size=11)
for n, x in [('play sleep anim', 60), ('Smart Object: stool', 320), ('Smart Object: plot', 580)]:
    f.rect(x, 248, 220, 28, fill='g', stroke='g', op=.15, r=4); f.text(x + 10, 266, 'task: ' + n, size=10.5)
f.note(60, 320, 'states are picked top to bottom by enter conditions; when the active state', size=13)
f.note(60, 338, 'completes or an event arrives, the tree picks again from the root', size=13)
f.save('i5-statetree')
