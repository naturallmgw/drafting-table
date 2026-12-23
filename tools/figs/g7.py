from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Interact by looking; items are data; the inventory is a list of stacks', size=15, weight=700, mono=False)
f.rect(30, 140, 36, 70, fill='b', stroke='b', op=.3, r=12); f.line(66, 160, 270, 150, stroke='acc', sw=2, dash='6 4')
f.text(90, 140, 'trace 250 cm every 0.1 s', size=11, fill='acc', mono=False)
f.box(270, 120, 220, 60, 'BP_Pickup', col='g', sub='implements Interactable')
f.text(270, 206, 'prompt: "E  Pick up Potion ×3"', size=11, fill='mute')
f.box(270, 250, 220, 60, 'DA_Potion', col='l', sub='name, icon, max stack')
f.path('M380 180 V248', stroke='mute', arrow=True, dash='4 3'); f.text(388, 230, 'Item', size=10.5, fill='mute')
f.text(540, 70, 'UInventoryComponent  (8 slots)', size=13, weight=700)
slots = [('Potion', '3/5'), ('Potion', '5/5'), ('Key', '1/1'), ('Arrows', '40/99'), ('', ''), ('', ''), ('', ''), ('', '')]
for i, (n, c) in enumerate(slots):
    x = 540 + (i % 4) * 82; y = 86 + (i // 4) * 82
    f.rect(x, y, 74, 74, fill='u' if n else 'none', stroke='u', op=.16, r=4)
    if n: f.text(x + 37, y + 34, n, size=11.5, anchor='middle', weight=700); f.text(x + 37, y + 56, c, size=10.5, anchor='middle', fill='mute')
f.note(540, 280, 'Add 4 potions: 2 top up slot 1 (3 → 5),', size=14)
f.note(540, 302, 'slot 2 is full, so the other 2 start', size=14)
f.note(540, 324, 'a new stack in the first empty slot.', size=14)
f.save('g7-inventory')
