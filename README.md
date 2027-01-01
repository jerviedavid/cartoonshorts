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
reference with `--reference` or a different output with `--output`. The
`assets/narration_voice/` directory and Chatterbox environment are excluded from Git.
Use a recording only when you have permission to clone that speaker's voice.

### Experimental Filipino fine-tuning

The local Filipino LoRA workflow uses the installed `chatterbox-tts` model and
the `ms` language tag as an approximation; Filipino is not a natively supported
language. The preparation step downloads the Filipino FLEURS training shard
(CC BY 4.0), keeps 1.5–15 second clips, and writes 24 kHz mono WAVs and metadata
to `data/fil_ph/`. Training and inference use cached weights locally.

From the workspace root, with the local Chatterbox environment prepared:

```powershell
.\chatterbox-env\Scripts\python.exe .\prepare_filipino_data.py
.\chatterbox-env\Scripts\python.exe .\training\train_filipino.py --steps 5 --save-every 5 --output .\chatterbox-finetuning-multilingual\checkpoints_dry_run
.\chatterbox-env\Scripts\python.exe .\training\train_filipino.py --steps 2000 --save-every 500 --output .\chatterbox-finetuning-multilingual\checkpoints_filipino
.\chatterbox-env\Scripts\python.exe .\training\merge_filipino.py .\chatterbox-finetuning-multilingual\checkpoints_filipino\checkpoint-2000
.\chatterbox-env\Scripts\python.exe .\test_filipino_tts.py C:\path\to\authorized-reference.wav --output .\taglish_test.wav
```

Omit the reference argument to use the model's built-in voice. The trainer
refuses to overwrite a nonempty output directory and logs training loss at each
step and held-out loss at checkpoints. The held-out check uses up to ten clips;
it does not establish speech quality or rule out overfitting. The cloned trainer
repository and model/data files are local artifacts, not part of this repository.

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
