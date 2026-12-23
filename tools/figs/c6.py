from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'A C++ base class, Blueprint children: who writes what', size=15, weight=700, mono=False)
f.rect(20, 50, 500, 300, fill='c', stroke='c', op=.06, r=4); f.text(36, 74, 'AWeaponBase  (C++, programmer)', size=13, weight=700)
rows = [('UPROPERTY(EditDefaultsOnly)', 'Damage, FireRate, MagSize', 'tuned per child'),
        ('UFUNCTION(BlueprintCallable)', 'StartFire(), Reload()', 'BP can call'),
        ('UFUNCTION(BlueprintPure)', 'GetAmmo() const', 'no exec pins'),
        ('BlueprintImplementableEvent', 'OnFired()', 'no C++ body; BP adds effects'),
        ('BlueprintNativeEvent', 'CanFire() + _Implementation', 'C++ default, BP may override')]
for i, (a, b, c) in enumerate(rows):
    y = 100 + i * 50
    f.text(36, y, a, size=11.5, fill='acc'); f.text(36, y + 18, b, size=12); f.text(290, y + 18, c, size=10.5, fill='mute', mono=False)
for i, (t, s) in enumerate([('BP_Pistol', 'Damage 20, MagSize 12'), ('BP_Shotgun', 'OnFired: 8 tracers'), ('BP_Railgun', 'CanFire: needs charge')]):
    y = 70 + i * 96
    f.box(600, y, 280, 60, t, col='b', sub=s)
    f.path(f'M598 {y + 30} C560 {y + 30}, 550 200, 522 200', stroke='b', arrow=True)
f.note(600, 352, 'child → parent: "is a" AWeaponBase', size=13)
f.text(20, 384, 'Systems, maths, loops over many things → C++.   Feel, effects, one-off level logic → Blueprint.', size=11.5, fill='mute', mono=False)
f.save('c6-split')
