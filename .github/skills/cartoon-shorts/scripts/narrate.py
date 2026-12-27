#!/usr/bin/env python3
"""Generate a narration WAV with Chatterbox and a consented voice reference."""
import argparse
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--text-file", required=True, help="UTF-8 text file containing the narration")
    parser.add_argument("--reference", required=True, help="voice reference audio")
    parser.add_argument("--output", required=True, help="output WAV file")
    parser.add_argument("--exaggeration", type=float, default=0.5)
    args = parser.parse_args()

    text_file = Path(args.text_file).expanduser().resolve()
    reference = Path(args.reference).expanduser().resolve()
    output = Path(args.output).expanduser().resolve()
    if not text_file.is_file():
        parser.error(f"there is no narration text file: {text_file}")
    if not reference.is_file():
        parser.error(f"there is no voice reference file: {reference}")
    if output == reference:
        parser.error("the narration output cannot overwrite the voice reference")
    if output.suffix.lower() != ".wav":
        parser.error("the narration output must have a .wav extension")
    if not 0 <= args.exaggeration <= 1:
        parser.error("--exaggeration must be between 0 and 1")
    text = text_file.read_text(encoding="utf-8-sig").strip()
    if not text:
        parser.error(f"the narration text file is empty: {text_file}")

    try:
        import torch
        import torchaudio
        from chatterbox.tts import ChatterboxTTS
    except ImportError as exc:
        parser.error(f"Chatterbox dependencies are unavailable in this environment: {exc}")

    device = "cuda" if torch.cuda.is_available() else "cpu"
    print(f"Loading Chatterbox on {device}; the first run may download model weights.", flush=True)
    model = ChatterboxTTS.from_pretrained(device)
    audio = model.generate(
        text,
        audio_prompt_path=str(reference),
        exaggeration=args.exaggeration,
    )
    output.parent.mkdir(parents=True, exist_ok=True)
    torchaudio.save(str(output), audio, model.sr)
    print(f"Generated {audio.shape[-1] / model.sr:.2f} seconds of narration.")
    print(output)


if __name__ == "__main__":
    main()
