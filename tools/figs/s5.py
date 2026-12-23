from svg import Fig
f = Fig(900, 330)
f.text(20, 28, 'Capstone 1: one short level, every system from the course', size=15, weight=700, mono=False)
stops = [('Main menu', '7-2'), ('Courtyard', 'move, interact 4-2, 4-7'), ('Guards', 'AI 6-2..6-6'), ('Checkpoint', 'save 4-8'), ('Boss arena', 'montages 5-3, music 8-7'), ('Victory', 'Sequencer 8-6')]
for i, (t, sub) in enumerate(stops):
    x = 24 + i * 146
    f.box(x, 70, 128, 56, t, col='i' if t == 'Boss arena' else 'c', size=12.5)
    f.text(x + 64, 146, sub, size=10.5, anchor='middle', fill='mute')
    if i: f.arrow(x - 16, 98, x - 2, 98)
f.lines(30, 200, ['Scope it small: one level, 10–15 minutes, one boss. Finish it before adding anything.', 'Order: blockout (2-6) → playable loop → enemies → UI and saving → art and sound → playtest → fix → package.', 'The new code here is the glue: a boss arena that locks the doors, runs the fight and ends the level.'], size=12, gap=24, mono=False)
f.save('s5-capstone')
