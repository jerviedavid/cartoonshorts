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
