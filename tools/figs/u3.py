from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'Inventory UI: the component owns the items; the grid only shows them', size=15, weight=700, mono=False)
f.box(40, 70, 220, 70, 'Inventory Component', col='g', sub='TArray of stacks (lesson 4-7)', size=12)
f.box(40, 200, 220, 70, 'OnInventoryChanged', col='g', sub='delegate', size=12)
f.arrow(150, 140, 150, 198, stroke='ink')
f.arrow(262, 235, 330, 200, stroke='ink'); f.text(268, 210, 'Refresh()', size=10.5, fill='mute')
for r in range(3):
    for c in range(5):
        x, y = 340 + c * 64, 80 + r * 64
        filled = (r * 5 + c) in (0, 1, 3, 6, 7, 11)
        f.rect(x, y, 56, 56, fill='c' if filled else 'none', stroke='c', op=.25 if filled else 1, r=6)
f.text(340, 300, 'WBP_InventoryGrid: one slot widget per stack', size=11)
f.path('M396 108 C470 30, 560 40, 596 172', stroke='acc', sw=2, arrow=True, dash='5 3')
f.text(470, 52, 'drag: slot 1 → slot 10', size=11, fill='acc')
f.lines(680, 80, ['OnDragDetected:', '  make the drag operation', '  (payload: slot index)', 'OnDrop on the target slot:', '  ask the component to', '  move or swap stacks', 'component changes →', '  grid refreshes'], size=11)
f.save('u3-inventory')
