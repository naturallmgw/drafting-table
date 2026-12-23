from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'A delegate is a list of "call me when" — the plate doesn\'t know who\'s listening', size=15, weight=700, mono=False)
f.box(40, 140, 200, 80, 'APressurePlate', col='c', sub='OnPlateChanged.Broadcast(true)')
f.note(48, 250, 'needs tag Weight.Heavy', size=14)
L = [('ADoor', 'AddDynamic → Open()', 'g', 60), ('ALamp', 'AddUObject → SetLit()', 'i', 150), ('BP_Alarm', 'Bind Event in Blueprint', 'b', 240)]
for t, s, col, y in L:
    f.box(560, y, 280, 60, t, col=col, sub=s)
    f.path(f'M242 180 C400 180, 400 {y + 30}, 558 {y + 30}', stroke='ink', sw=1.6, arrow=True)
f.text(330, 120, 'broadcast', size=11, fill='mute')
f.text(40, 320, 'Single (one listener, may return a value)  ·  Multicast (many, no return)  ·  Dynamic (Blueprint can bind, slower)', size=11.5, fill='mute', mono=False)
f.text(40, 344, 'Interfaces: "can you be interacted with?"  ·  Gameplay tags: "what kind of thing are you?"  (Weight.Heavy, Status.Stunned)', size=11.5, fill='mute', mono=False)
f.save('c7-delegates')
