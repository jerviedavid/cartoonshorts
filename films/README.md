# Films

Put each generated scene (`<name>.cpp`) and its optional timing file
(`<name>_timing.txt`) here. Rendered video, stills,
and build intermediates are written to `out/<name>/` and are excluded from Git.

Start a scene from the repository root:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py new walker my_film --to films
```

A narrated story has its own folder, for example `night_baker/`: `story.json` and
`storyboard.json` are written by hand, `<name>_timing.txt`, `captions.inc`,
`subtitles.srt`, `narration.wav`, `asset_manifest.json` and `production_report.md`
by `studio.py`. The finished film is `night_baker/out/night_baker_final.mp4`.

For narration, create a UTF-8 text file and generate a voice-matched WAV:

```powershell
py .github\skills\cartoon-shorts\scripts\short.py narrate narration.txt
py .github\skills\cartoon-shorts\scripts\short.py preview my_film.cpp --voice narration.wav
```
