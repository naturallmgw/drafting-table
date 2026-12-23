from svg import Fig
f = Fig(900, 360)
f.text(20, 28, 'From symptom to tool: which debugger answers which question', size=15, weight=700, mono=False)
rows = [('"Did this code run at all?"', 'Print String, or a breakpoint (F9) on the first node', 'a'),
        ('"What was the value here?"', 'Breakpoint, then hover the pin or add a Watch', 'b'),
        ('"Which actor is this graph showing?"', 'Debug Object dropdown in the Blueprint toolbar', 'c'),
        ('"Why did it say Accessed None?"', 'Message Log after Stop: click the link to the node', 'g'),
        ('"In what order did things happen?"', 'Output Log with timestamps; Blueprint Debugger call stack', 'n'),
        ('"What was the AI or physics doing over time?"', 'Visual Logger (Tools > Debug > Visual Logger)', 'i')]
for i, (q, tool, col) in enumerate(rows):
    y = 54 + i * 46
    f.rect(20, y, 360, 34, fill=col, stroke=col, op=.12, r=3); f.text(32, y + 22, q, size=12, weight=700, mono=False)
    f.arrow(384, y + 17, 424, y + 17, stroke='mute')
    f.text(432, y + 22, tool, size=12, mono=False)
f.note(20, 340, 'Debug by asking one question at a time and choosing the tool that answers it. Guessing and changing things is slower.', size=14)
f.save('b5-tools')
