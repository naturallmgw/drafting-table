# Drafting Table

An Unreal Engine 5 course, drawn like a set of blueprints: the editor, Blueprints, Unreal's C++, characters and guns, animation, AI, UI, lighting, multiplayer and shipping a game.

Live: https://naturallmgw.github.io/drafting-table/

- Built with Astro and MDX; deployed to GitHub Pages by `.github/workflows/deploy.yml` on every push to `main`.
- Lessons are `src/pages/lessons/*.mdx`; the course plan is `src/data/curriculum.js`.
- `python3 tools/check.py` compiles every lesson's C++ with g++ against `tools/stubs/` (a hand-written model of the Unreal API, not the real engine) and checks figures, quizzes, exercises and videos.
- Figures are drawn by the scripts in `tools/figs/` into `src/figs/`.
- Progress ("Mark drawing complete") is kept in the browser and synced to an NLM Learn account by https://naturallmgw.github.io/sync.js.
