from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Two objects collide only if both agree: the weaker response wins', size=15, weight=700, mono=False)
cols = ['WorldStatic', 'WorldDynamic', 'Pawn', 'PhysicsBody', 'Visibility', 'Camera']
rows = [('BlockAll (wall)', ['B', 'B', 'B', 'B', 'B', 'B']),
        ('Pawn (capsule)', ['B', 'B', 'B', 'B', 'I', 'I']),
        ('PhysicsActor (pin)', ['B', 'B', 'B', 'B', 'B', 'B']),
        ('Trigger (box)', ['O', 'O', 'O', 'O', 'I', 'I']),
        ('NoCollision', ['I', 'I', 'I', 'I', 'I', 'I'])]
X0, Y0, CW, RH = 200, 74, 100, 34
for j, c in enumerate(cols): f.text(X0 + j * CW + CW / 2, Y0 - 10, c, size=11, anchor='middle', fill='mute')
col = {'B': 'bad', 'O': 'i', 'I': 'dim'}
name = {'B': 'Block', 'O': 'Overlap', 'I': 'Ignore'}
for i, (r, vals) in enumerate(rows):
    y = Y0 + i * RH
    f.text(20, y + 22, r, size=12, weight=700)
    for j, v in enumerate(vals):
        f.rect(X0 + j * CW + 3, y + 3, CW - 6, RH - 6, fill=col[v], stroke=col[v], op=.18, r=3)
        f.text(X0 + j * CW + CW / 2, y + 22, name[v], size=11, anchor='middle')
f.text(20, Y0 - 10, 'preset ↓ / channel →', size=11, fill='mute')
y = Y0 + len(rows) * RH + 26
f.text(20, y, 'Pawn meets Trigger:  Pawn says Block for WorldDynamic, Trigger says Overlap for Pawn  →  min(Block, Overlap) = Overlap', size=12)
f.text(20, y + 22, 'Pawn meets Wall:     both Block                                                     →  Block, and Event Hit if enabled', size=12)
f.text(20, y + 44, 'Pin meets Trigger:   Overlap, but only if both have Generate Overlap Events ticked', size=12)
f.note(20, y + 76, 'Block > Overlap > Ignore. Each side looks up the OTHER object\'s type in its own responses; the weaker answer is what happens.', size=14)
f.save('a5-responses')
