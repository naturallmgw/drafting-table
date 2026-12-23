from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'Reflection: the macros let the engine see your class while it runs', size=15, weight=700, mono=False)
code = ['UCLASS(Blueprintable)', 'class ATurret : public AActor', '{', '    GENERATED_BODY()', '',
        '    UPROPERTY(EditAnywhere, Category="Turret")', '    float FireRate = 2.f;', '',
        '    UPROPERTY(VisibleAnywhere)', '    TObjectPtr<USceneComponent> Muzzle;', '',
        '    UFUNCTION(BlueprintCallable)', '    void Fire();', '};']
f.rect(20, 46, 380, 330, fill='panel', stroke='line', r=4)
for i, t in enumerate(code):
    col = 'acc' if t.strip().startswith(('UCLASS', 'UPROPERTY', 'UFUNCTION', 'GENERATED')) else 'ink'
    f.text(34, 70 + i * 22, t, size=12, fill=col)
f.box(440, 170, 140, 60, 'UHT', col='acc', sub='+ generated code')
f.arrow(400, 200, 438, 200, stroke='ink')
uses = [('Details panel', 'shows FireRate, keeps your edits', 'a'), ('Blueprints', 'can call Fire, subclass ATurret', 'b'),
        ('Saving / loading', 'serialises properties to .uasset', 'g'), ('Garbage collector', 'follows Muzzle so it stays alive', 'c'),
        ('Networking', 'replicates marked properties', 'm')]
for i, (t, s, col) in enumerate(uses):
    y = 52 + i * 66
    f.box(640, y, 240, 50, t, col=col, sub=s, size=12.5)
    f.path(f'M580 200 C610 200, 610 {y + 25}, 638 {y + 25}', stroke='mute', arrow=True)
f.note(420, 290, 'no macro → invisible', size=15)
f.note(420, 312, 'to all five', size=15)
f.save('c2-reflection')
