"""Synthesize a Taglish sample from a locally merged Chatterbox checkpoint."""

import argparse
import os
from pathlib import Path
from unittest.mock import patch

os.environ["HF_HUB_OFFLINE"] = "1"
os.environ["TRANSFORMERS_OFFLINE"] = "1"

ROOT = Path(__file__).resolve().parent


class UnusedChineseConverter:
    """Prevent Chatterbox from downloading an unrelated Chinese tokenizer."""

    def __init__(self, _model_dir):
        pass

    def __call__(self, _text):
        raise RuntimeError("Chinese tokenization is unavailable in this offline Malay-only script")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "audio_prompt", type=Path, nargs="?",
        help="A WAV voice reference you are authorized to use (default: built-in voice)",
    )
    parser.add_argument(
        "--model",
        type=Path,
        default=ROOT / "models" / "chatterbox-filipino-merged",
    )
    parser.add_argument("--output", type=Path, default=ROOT / "output_taglish.wav")
    parser.add_argument("--device", choices=("cpu", "cuda"), default="cuda")
    parser.add_argument("--text", default="Kumusta ka? Tara, let's grab some coffee pagkatapos ng trabaho.")
    args = parser.parse_args()

    if args.audio_prompt is not None and not args.audio_prompt.is_file():
        parser.error(f"Reference audio does not exist: {args.audio_prompt}")
    if not args.model.is_dir():
        parser.error(f"Merged checkpoint does not exist: {args.model}")
    if args.output.exists():
        parser.error(f"Refusing to overwrite existing output: {args.output}")

    import torch
    import torchaudio
    from chatterbox.mtl_tts import ChatterboxMultilingualTTS

    if args.device == "cuda" and not torch.cuda.is_available():
        parser.error("CUDA is unavailable; pass --device cpu to use the CPU")
    with patch(
        "chatterbox.models.tokenizers.tokenizer.ChineseCangjieConverter",
        UnusedChineseConverter,
    ):
        model = ChatterboxMultilingualTTS.from_local(args.model, device=args.device)
    audio = model.generate(
        args.text,
        language_id="ms",
        audio_prompt_path=str(args.audio_prompt) if args.audio_prompt else None,
        cfg_weight=0.35,
        exaggeration=0.55,
    )
    torchaudio.save(str(args.output), audio.cpu(), model.sr)
    print(f"Saved {args.output}")


if __name__ == "__main__":
    main()
