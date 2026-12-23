from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'Saving: copy what matters into a SaveGame, write it to a slot', size=15, weight=700, mono=False)
f.box(24, 70, 220, 200, '', col='b', fill_op=.05); f.text(38, 94, 'The running game', size=13, weight=700)
f.lines(38, 120, ['player location, health', 'inventory stacks', 'quest progress', 'door 7 open', 'crate 12 broken', 'gold 340'], size=11.5)
f.box(330, 70, 240, 200, '', col='g', fill_op=.08); f.text(344, 94, 'UMySaveGame (USaveGame)', size=13, weight=700)
f.lines(344, 120, ['int32 Version = 3', 'FTransform PlayerTransform', 'float Health', 'TArray<FItemStack> Items', 'TSet<FName> OpenedDoors', 'TSet<FName> BrokenCrates'], size=11.5)
f.arrow(246, 170, 328, 170, stroke='ink'); f.text(250, 160, 'gather', size=11, fill='mute')
for i, n in enumerate(['Slot_0  "Forest, 2 h 13 m"', 'Slot_1  "Castle, 5 h 02 m"', 'Slot_2  (empty)']):
    y = 80 + i * 66
    f.rect(650, y, 220, 48, fill='a', stroke='a', op=.14 if i < 2 else .04, r=4); f.text(662, y + 29, n, size=11.5)
f.path('M572 170 C610 170, 610 104, 648 104', stroke='ink', arrow=True); f.text(578, 196, 'SaveGameToSlot', size=10.5, fill='mute')
f.note(24, 320, 'Save ids and numbers, never pointers: actors are rebuilt when the level loads.', size=14)
f.note(24, 344, 'On load, the level spawns as designed; then the save says what changed.', size=14, fill='mute')
f.save('g8-save')
