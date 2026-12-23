from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'Three string types for three jobs, and three containers', size=15, weight=700, mono=False)
S = [('FName', 'identifiers', 'a', ['Sword_Iron, Muzzle, bone names', 'stored once, compared fast', 'case-insensitive, not for display']),
     ('FString', 'working text', 'c', ['build, split, search, format', 'mutable, like std::string', 'logs, file paths, debug']),
     ('FText', 'player-facing text', 'g', ['UI labels, item names', 'translatable, culture-aware numbers', 'never compare it'])]
for i, (t, s, col, ls) in enumerate(S):
    x = 24 + i * 290
    f.box(x, 50, 260, 54, t, col=col, sub=s, size=15)
    f.lines(x + 6, 126, ['· ' + l for l in ls], size=11.5, mono=False)
f.text(24, 200, 'FName → FString:  Name.ToString()      FString → FName:  FName(*S)', size=10.5, fill='mute')
f.text(24, 218, 'FString → FText:  FText::FromString(S), only for text you can\'t localise', size=10.5, fill='mute')
C = [('TArray<T>', 'ordered list, by index', ['0', '1', '2', '3'], ['Sword', 'Gem', 'Gem', 'Key']),
     ('TMap<K,V>', 'key → value, keys unique', ['Gem', 'Key', 'Sword'], ['2', '1', '1']),
     ('TSet<T>', 'unique values, fast "contains?"', ['Gem', 'Key', 'Sword'], None)]
for i, (t, s, ks, vs) in enumerate(C):
    x = 24 + i * 290
    f.text(x, 248, t, size=14, weight=700); f.text(x + 104, 248, s, size=11, fill='mute', mono=False)
    if vs and t.startswith('TArray'):
        f.cells(x, 262, vs, w=62, col='c', labels=ks, size=11.5)
    elif vs:
        f.cells(x, 262, ks, w=62, col='c', size=11.5); f.cells(x, 300, vs, w=62, col='g', size=11.5)
        f.text(x + 196, 282, 'keys', size=10, fill='mute'); f.text(x + 196, 320, 'values', size=10, fill='mute')
    else:
        f.cells(x, 262, ks, w=62, col='a', size=11.5)
f.note(24, 380, 'UE_LOG(LogLoot, Log, TEXT("Dropped %s"), *Item.ToString());   ← * turns FString into TCHAR*', size=13)
f.save('c4-types')
