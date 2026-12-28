# Cartoon Shorts

Create inked, cut-out style animated vertical shorts in this workspace. The
repository skill at `.github/skills/cartoon-shorts/` directs scene creation and
uses the bundled C++ renderer to produce 1080 x 1920, 30 fps videos.

## Get started

1. In Copilot Chat, ask it to check the Cartoon Shorts prerequisites.
2. Install any missing tools only after reviewing the install command:
   Python 3.9+, a C++20 compiler, FFmpeg with `libx264`, and OpenGL 4.1.
3. Ask Copilot for a scene, for example: “Make a short where Ivy waits at a
   rainy bus stop, hears something, turns around, and gets startled.”
4. Review the storyboard and rendered stills, iterate on the preview, then
   render the final film.

Scenes and timing files belong in `films/`. Rendered files and intermediate
builds go under `films/out/` and are ignored by Git.

## Voice narration

Put narration text in a UTF-8 file and generate a WAV with the local Chatterbox
environment. By default, the `zd3.wav` voice reference is used:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py narrate films\narration.txt
py .github\skills\cartoon-shorts\scripts\short.py preview films\my_film.cpp --voice films\narration.wav
```

The generated WAV is saved beside the text file. You can set a different
reference with `--reference` or a different output with `--output`. The voice
reference and Chatterbox environment are local-only and excluded from Git.
Use a recording only when you have permission to clone that speaker's voice.

## Narrated stories and the asset library

`films/night_baker/` is a complete 56-second story. Reusable characters, places,
props, effects and sounds live in `assets/library/` and are listed in
`assets/library/asset_manifest.json`. `studio.py` searches the library, speaks the
narration, cuts the film on the spoken words and mixes and checks the result:

```powershell
$env:CHATTERBOX_ENV = "C:\path\to\chatterbox-env"
$env:CARTOON_VOICE = "C:\path\to\voice.wav"
py .github\skills\cartoon-shorts\scripts\studio.py find bakery
py .github\skills\cartoon-shorts\scripts\studio.py voice films\night_baker
py .github\skills\cartoon-shorts\scripts\short.py film films\night_baker\night_baker.cpp
py .github\skills\cartoon-shorts\scripts\studio.py finish films\night_baker
```

To run the renderer directly from the repository root:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py check
py .github\skills\cartoon-shorts\scripts\short.py templates
py .github\skills\cartoon-shorts\scripts\short.py new walker my_film --to films
py .github\skills\cartoon-shorts\scripts\short.py preview films\my_film.cpp
py .github\skills\cartoon-shorts\scripts\short.py film films\my_film.cpp
```

See `.github/skills/cartoon-shorts/README.md` and
`.github/skills/cartoon-shorts/reference/` for the renderer requirements,
available scene APIs, and examples.
