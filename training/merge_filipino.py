"""Merge a Filipino LoRA adapter into a standalone Chatterbox checkpoint."""

import argparse
import gc
import os
import shutil
from pathlib import Path

os.environ["HF_HUB_OFFLINE"] = "1"
os.environ["TRANSFORMERS_OFFLINE"] = "1"

import torch
from huggingface_hub import snapshot_download
from peft import PeftModel
from safetensors.torch import load_file, save_file

from chatterbox.models.t3 import T3
from chatterbox.models.t3.modules.t3_config import T3Config


ROOT = Path(__file__).resolve().parent.parent
OTHER_FILES = (
    "ve.pt", "s3gen.pt", "grapheme_mtl_merged_expanded_v1.json",
    "conds.pt", "Cangjie5_TC.json",
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("adapter", type=Path)
    parser.add_argument("--output", type=Path, default=ROOT / "models" / "chatterbox-filipino-merged")
    parser.add_argument("--device", choices=("cpu", "cuda"), default="cuda")
    args = parser.parse_args()
    if not (args.adapter / "adapter_config.json").is_file():
        parser.error(f"Adapter configuration not found: {args.adapter}")
    if args.output.exists():
        raise FileExistsError(f"Refusing to overwrite {args.output}")
    if args.device == "cuda" and not torch.cuda.is_available():
        raise RuntimeError("CUDA is unavailable; pass --device cpu")

    base = Path(snapshot_download(
        "ResembleAI/chatterbox",
        local_files_only=True,
        allow_patterns=[*OTHER_FILES, "t3_mtl23ls_v2.safetensors"],
    ))
    for name in OTHER_FILES:
        if not (base / name).is_file():
            raise FileNotFoundError(f"Missing cached base model file: {base / name}")
    with torch.device("meta"):
        t3 = T3(T3Config.multilingual())
    base_weights = load_file(str(base / "t3_mtl23ls_v2.safetensors"), device="cpu")
    t3.load_state_dict(base_weights, assign=True)
    del base_weights
    t3.tfmr.rotary_emb = type(t3.tfmr.rotary_emb)(t3.cfg, device=args.device)
    t3.to(args.device)
    gc.collect()
    t3.tfmr = PeftModel.from_pretrained(t3.tfmr, args.adapter)
    t3.tfmr.eval()
    generator = torch.Generator(device=args.device).manual_seed(42)
    embeds = torch.randn(
        1, 8, t3.cfg.hidden_size, generator=generator, device=args.device
    )
    with torch.inference_mode():
        expected = t3.tfmr(inputs_embeds=embeds, use_cache=False).last_hidden_state
        t3.tfmr = t3.tfmr.merge_and_unload()
        actual = t3.tfmr(inputs_embeds=embeds, use_cache=False).last_hidden_state
    if not torch.allclose(expected, actual, rtol=1e-4, atol=1e-4):
        error = (expected - actual).abs().max().item()
        raise RuntimeError(f"Merged transformer differs from adapter output: max error {error}")
    args.output.mkdir(parents=True, exist_ok=False)
    for name in OTHER_FILES:
        shutil.copy2(base / name, args.output / name)
    weights = {name: value.detach().cpu().contiguous() for name, value in t3.state_dict().items()}
    save_file(weights, str(args.output / "t3_mtl23ls_v2.safetensors"))
    print(f"Merged checkpoint saved to {args.output.resolve()}")


if __name__ == "__main__":
    main()
