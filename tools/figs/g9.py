from svg import Fig
f = Fig(900, 400)
f.text(20, 28, 'GAS: the ability system component ties it all together', size=15, weight=700, mono=False)
f.box(320, 150, 260, 80, 'AbilitySystemComponent', col='acc', sub='on the character (or PlayerState)')
items = [(30, 60, 'Attribute Set', 'Health, MaxHealth, Stamina', 'g'), (620, 60, 'Gameplay Abilities', 'GA_Dash, GA_DrinkPotion', 'c'),
         (30, 280, 'Gameplay Effects', 'GE_Heal, GE_StaminaCost', 'l'), (620, 280, 'Tags and cues', 'State.Dashing, GameplayCue.Heal', 'i')]
for x, y, t, s, col in items:
    f.box(x, y, 250, 62, t, col=col, sub=s, size=13)
    f.path(f'M{x + 125} {y + (62 if y < 150 else 0)} L{360 if x < 300 else 540} {150 if y < 150 else 230}', stroke='mute', sw=1.2, dash='4 3')
f.note(296, 268, 'Ability: "can I? (tags, cost, cooldown) → do it"', size=13)
f.note(296, 290, 'Effect: "change attributes and tags"', size=13)
f.note(296, 312, 'Cue: "show it: particles, sound"', size=13)
f.text(20, 384, 'Worth it for many abilities, buffs and attributes, or multiplayer prediction. A single sprint button doesn\'t need it.', size=11.5, fill='mute', mono=False)
f.save('g9-gas')
