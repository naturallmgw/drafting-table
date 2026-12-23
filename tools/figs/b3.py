from svg import Fig
f = Fig(900, 430)
f.text(20, 28, 'Four ways for Blueprints to talk, by who has to know about whom', size=15, weight=700, mono=False)
cells = [
 ('Direct reference', 'the switch holds a variable pointing at one door', 'Switch ──► Door', 'Switch knows Door exactly', 'a'),
 ('Cast', 'you have "some actor"; ask: are you a BP_Door?', 'Switch ──► (Cast) BP_Door', 'Switch depends on BP_Door\'s class', 'c'),
 ('Interface', 'call "Activate" on anything; each class answers its own way', 'Switch ──► BPI_Activatable ◄── Door, Lamp, Fan', 'Switch knows only the interface', 'b'),
 ('Event dispatcher', 'the switch announces "I was pressed"; listeners subscribe', 'Switch ◄── bound by ── Scoreboard, Sound', 'Switch knows nobody', 'g'),
]
for i, (t, d, pic, dep, col) in enumerate(cells):
    x = 20 + (i % 2) * 440; y = 50 + (i // 2) * 170
    f.rect(x, y, 420, 150, fill=col, stroke=col, op=.08, r=3)
    f.text(x + 14, y + 26, t, size=15, weight=700, mono=False)
    f.text(x + 14, y + 48, d, size=11.5, fill='mute', mono=False)
    f.text(x + 14, y + 88, pic, size=12.5)
    f.note(x + 14, y + 128, dep, size=14)
f.text(20, 404, 'Arrows point from the caller to what it must know. Fewer arrows into specific classes = Blueprints you can reuse and', size=12, fill='mute', mono=False)
f.text(20, 422, 'load separately. A cast also loads the class it casts to (and everything that class uses) into memory.', size=12, fill='mute', mono=False)
f.save('b3-talking')
