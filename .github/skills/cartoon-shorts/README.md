# Cartoon Shorts skill

This repository-scoped Copilot skill is installed at
`.github/skills/cartoon-shorts/`. Copilot can use it when you ask for a
cartoon short, a scene change, or a render.

The renderer needs Python 3.9+, a C++20 compiler, FFmpeg with `libx264`, and
OpenGL 4.1. From the repository root, check setup with:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py check
```

Generated scenes go in the repository's `films/` directory. The skill's
`reference/`, `templates/`, and `cookbook/` folders explain the scene API and
show working examples; `scripts/short.py` drives the bundled renderer in
`engine/`.

To make a voice-matched narration clip, save the spoken text as UTF-8 in
`films/narration.txt`, then run:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py narrate films\narration.txt
py .github\skills\cartoon-shorts\scripts\short.py preview films\my_film.cpp --voice films\narration.wav
```

The default voice reference is `assets/narration_voice/zd3.wav`; the local
Chatterbox environment is `chatterbox-env/`. Only use a reference recording
with the speaker's permission.
