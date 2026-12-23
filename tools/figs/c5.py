from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'The garbage collector keeps what is reachable through UPROPERTY references', size=15, weight=700, mono=False)
N = {'root': (40, 170, 'Root set', 'GameInstance, World…', 'a'), 'pool': (230, 90, 'AProjectilePool', 'in the level', 'c'),
     'p1': (450, 50, 'Projectile 1', 'UPROPERTY TArray', 'c'), 'p2': (450, 130, 'Projectile 2', 'UPROPERTY TArray', 'c'),
     'w': (230, 250, 'UWeaponData', 'UPROPERTY TObjectPtr', 'c'), 'lost': (450, 250, 'UStats (raw ptr)', 'no UPROPERTY', 'bad'),
     'gone': (680, 170, 'orphan', 'nothing points here', 'mute')}
for k, (x, y, t, s, col) in N.items():
    f.box(x, y, 170, 54, t, col=col, sub=s, size=12.5, fill_op=.06 if k in ('lost', 'gone') else .14)
def A(a, b, **k):
    x1, y1 = N[a][0] + 170, N[a][1] + 27; x2, y2 = N[b][0], N[b][1] + 27
    f.path(f'M{x1} {y1} C{x1 + 30} {y1}, {x2 - 30} {y2}, {x2 - 2} {y2}', arrow=True, **k)
A('root', 'pool', stroke='ink', sw=1.8); A('pool', 'p1', stroke='ink', sw=1.8); A('pool', 'p2', stroke='ink', sw=1.8); A('root', 'w', stroke='ink', sw=1.8)
A('w', 'lost', stroke='bad', sw=1.5, dash='5 4')
f.note(440, 330, 'invisible to the GC: freed, pointer left dangling', size=14)
f.note(670, 250, 'collected on the next pass', size=14, fill='mute')
f.text(40, 378, 'Not UObjects (plain structs and classes)? Use TSharedPtr / TUniquePtr instead. A weak look-up? TWeakObjectPtr.', size=12, fill='mute', mono=False)
f.save('c5-gc')
