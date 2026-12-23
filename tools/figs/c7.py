from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'The plate announces; it never needs to know who is listening', size=15, weight=700, mono=False)
f.box(30, 140, 250, 80, 'APressurePlate', col='c', sub='OnPlateChanged.Broadcast(…)')
f.note(38, 250, 'counts only Weight.Heavy', size=14)
L = [('ASlidingDoor', 'interface: Execute_SetActivated', 'g', 60, True), ('ASignalLamp', 'native delegate: AddUObject', 'i', 150, False), ('BP_Alarm', 'dynamic delegate: Bind Event', 'b', 240, False)]
for t, s, col, y, dashed in L:
    f.box(560, y, 300, 60, t, col=col, sub=s)
    f.path(f'M282 180 C420 180, 420 {y + 30}, 558 {y + 30}', stroke='ink', sw=1.6, arrow=True, dash='6 4' if dashed else None)
f.text(330, 120, 'Targets[] →', size=11, fill='mute'); f.text(340, 236, 'broadcast', size=11, fill='mute')
f.text(30, 320, 'Single (one listener, may return a value)  ·  Multicast (many, no return)  ·  Dynamic (Blueprint can bind, slower)', size=11.5, fill='mute', mono=False)
f.text(30, 344, 'Interfaces: "can you be activated?"  ·  Gameplay tags: "what kind of thing are you?"  (Weight.Heavy, Status.Frozen)', size=11.5, fill='mute', mono=False)
f.save('c7-delegates')
