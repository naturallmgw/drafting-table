from svg import Fig
f = Fig(900, 380)
f.text(20, 28, 'State goes down by replication; requests go up by Server RPCs', size=15, weight=700, mono=False)
f.box(340, 60, 220, 70, 'Server', col='i', sub='Door: bOpen = true', size=13)
for x, t in [(40, 'Client A'), (640, 'Client B')]:
    f.box(x, 220, 220, 70, t, col='c', sub='OnRep_Open → play anim', size=13)
f.path('M150 218 C150 160, 300 120, 338 100', stroke='acc', sw=2, arrow=True); f.text(150, 160, 'ServerTryOpen()', size=11, fill='acc')
f.path('M450 132 C450 180, 200 190, 160 218', stroke='ok', sw=2, arrow=True, dash='5 3')
f.path('M450 132 C450 180, 700 190, 740 218', stroke='ok', sw=2, arrow=True, dash='5 3')
f.text(580, 140, 'bOpen replicates (ReplicatedUsing)', size=11, fill='ok')
f.lines(40, 320, ['Server RPC: client → server ("I pressed E"). Validate it there.', 'Client RPC: server → one owning client ("you got a kill").', 'NetMulticast RPC: server → everyone now, not to late joiners (one-off effects).'], size=12, mono=False)
f.save('m2-replication')
