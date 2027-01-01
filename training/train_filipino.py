"""LoRA fine-tuning for the prepared Filipino FLEURS dataset."""

import argparse
import csv
import json
import math
import os
import random
from pathlib import Path
from unittest.mock import patch

os.environ["HF_HUB_OFFLINE"] = "1"
os.environ["TRANSFORMERS_OFFLINE"] = "1"

import librosa
import numpy as np
import soundfile as sf
import torch
import torch.nn.functional as F
from huggingface_hub import snapshot_download
from peft import LoraConfig, get_peft_model

from chatterbox.models.s3tokenizer import S3_SR
from chatterbox.models.t3.modules.cond_enc import T3Cond
from chatterbox.mtl_tts import ChatterboxMultilingualTTS, punc_norm


ROOT = Path(__file__).resolve().parent.parent


class UnusedChineseConverter:
    """Keep Malay-only training from downloading an unrelated tokenizer."""

    def __init__(self, _model_dir):
        pass

    def __call__(self, _text):
        raise RuntimeError("Chinese tokenization is unavailable in this offline Malay-only trainer")


def load_samples(data_dir):
    with (data_dir / "metadata.csv").open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    samples = []
    for row in rows:
        if row.get("language_id") != "ms" or not row.get("transcription", "").strip():
            raise ValueError(f"Invalid language or transcription: {row}")
        audio = (data_dir / row["file_name"]).resolve()
        if not audio.is_relative_to(data_dir.resolve()) or not audio.is_file():
            raise ValueError(f"Invalid audio path: {audio}")
        samples.append((audio, row["transcription"]))
    if len(samples) < 2:
        raise ValueError("At least two valid samples are needed for training and validation")
    return samples


def speech_loss(model, sample, device):
    audio, sr = sf.read(sample[0], dtype="float32")
    if sr != 24000 or audio.ndim != 1 or not np.isfinite(audio).all():
        raise ValueError(f"Expected finite 24 kHz mono audio: {sample[0]}")
    audio_16k = librosa.resample(audio, orig_sr=sr, target_sr=S3_SR)
    if len(audio_16k) < S3_SR:
        raise ValueError(f"Audio is too short: {sample[0]}")
    with torch.no_grad():
        tokenizer = model.s3gen.tokenizer
        prompt, _ = tokenizer.forward(
            [audio_16k[:model.ENC_COND_LEN]],
            max_len=model.t3.hp.speech_cond_prompt_len,
        )
        tokens, lengths = tokenizer.forward([audio_16k])
        length = int(lengths[0].item())
        if length < 1:
            raise ValueError(f"No speech tokens: {sample[0]}")
        tokens = tokens[:, :length].to(device)
        voice = model.ve.embeds_from_wavs([audio_16k], sample_rate=S3_SR)
        voice = torch.from_numpy(voice).mean(dim=0, keepdim=True).to(device)
        cond = T3Cond(
            speaker_emb=voice,
            cond_prompt_speech_tokens=prompt.to(device),
            emotion_adv=torch.full((1, 1, 1), 0.5, device=device),
        )
        text = model.tokenizer.text_to_tokens(
            punc_norm(sample[1]), language_id="ms"
        ).to(device)
        text = F.pad(text, (1, 0), value=model.t3.hp.start_text_token)
        text = F.pad(text, (0, 1), value=model.t3.hp.stop_text_token)
        inputs = F.pad(tokens, (1, 0), value=model.t3.hp.start_speech_token)
        targets = F.pad(tokens, (0, 1), value=model.t3.hp.stop_speech_token)
        embeds, cond_length = model.t3.prepare_input_embeds(
            t3_cond=cond, text_tokens=text, speech_tokens=inputs
        )
    hidden = model.t3.tfmr(inputs_embeds=embeds, use_cache=False).last_hidden_state
    logits = model.t3.speech_head(hidden[:, cond_length + text.shape[1]:])
    if logits.shape[:2] != targets.shape:
        raise RuntimeError(f"Speech logits/targets mismatch: {logits.shape}, {targets.shape}")
    loss = F.cross_entropy(logits.float().reshape(-1, logits.shape[-1]), targets.reshape(-1))
    if not torch.isfinite(loss):
        raise RuntimeError(f"Non-finite loss for {sample[0]}: {loss.item()}")
    return loss


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", type=Path, default=ROOT / "data" / "fil_ph")
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--steps", type=int, default=2000)
    parser.add_argument("--save-every", type=int, default=500)
    parser.add_argument("--learning-rate", type=float, default=2e-5)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--stress-test", action="store_true", help="Use the longest training clip first")
    args = parser.parse_args()
    if args.steps < 1 or args.save_every < 1 or args.learning_rate <= 0:
        parser.error("steps, save-every, and learning-rate must be positive")
    if args.output.exists() and any(args.output.iterdir()):
        raise FileExistsError(f"Refusing to overwrite {args.output}")
    if not torch.cuda.is_available():
        raise RuntimeError("CUDA is required for this training configuration")
    random.seed(args.seed)
    torch.manual_seed(args.seed)
    samples = load_samples(args.data)
    random.shuffle(samples)
    validation_size = max(1, len(samples) // 10)
    validation, training = samples[:validation_size], samples[validation_size:]

    base = snapshot_download(
        "ResembleAI/chatterbox",
        local_files_only=True,
        allow_patterns=[
            "ve.pt", "t3_mtl23ls_v2.safetensors", "s3gen.pt",
            "grapheme_mtl_merged_expanded_v1.json", "conds.pt", "Cangjie5_TC.json",
        ],
    )
    with patch(
        "chatterbox.models.tokenizers.tokenizer.ChineseCangjieConverter",
        UnusedChineseConverter,
    ):
        model = ChatterboxMultilingualTTS.from_local(base, device="cuda")
    for component in (model.t3, model.ve, model.s3gen):
        component.requires_grad_(False)
    model.ve.eval()
    model.s3gen.eval()
    model.t3.tfmr = get_peft_model(
        model.t3.tfmr,
        LoraConfig(
            r=8,
            lora_alpha=16,
            lora_dropout=0.05,
            target_modules=["q_proj", "k_proj", "v_proj", "o_proj"],
            bias="none",
        ),
    )
    model.t3.tfmr.gradient_checkpointing_enable(
        gradient_checkpointing_kwargs={"use_reentrant": False}
    )
    trainable = [p for p in model.t3.tfmr.parameters() if p.requires_grad]
    if not trainable:
        raise RuntimeError("No trainable LoRA parameters were found")
    optimizer = torch.optim.AdamW(trainable, lr=args.learning_rate)
    dtype = torch.bfloat16 if torch.cuda.is_bf16_supported() else torch.float16
    scaler = torch.amp.GradScaler("cuda", enabled=dtype == torch.float16)
    args.output.mkdir(parents=True, exist_ok=True)
    log_path = args.output / "loss.jsonl"
    order = list(training)
    random.shuffle(order)
    if args.stress_test:
        longest = max(order, key=lambda sample: sf.info(sample[0]).duration)
        order.remove(longest)
        order.append(longest)
    with log_path.open("x", encoding="utf-8") as log:
        for step in range(1, args.steps + 1):
            if not order:
                order = list(training)
                random.shuffle(order)
            sample = order.pop()
            model.t3.tfmr.train()
            optimizer.zero_grad(set_to_none=True)
            with torch.autocast(device_type="cuda", dtype=dtype):
                loss = speech_loss(model, sample, "cuda")
            scaler.scale(loss).backward()
            scaler.unscale_(optimizer)
            grad_norm = torch.nn.utils.clip_grad_norm_(trainable, 1.0, error_if_nonfinite=True)
            if not math.isfinite(float(grad_norm)) or float(grad_norm) == 0:
                raise RuntimeError(f"Invalid LoRA gradient at step {step}: {grad_norm}")
            scaler.step(optimizer)
            scaler.update()
            record = {"step": step, "train_loss": loss.item(), "grad_norm": float(grad_norm)}
            if step % args.save_every == 0 or step == args.steps:
                model.t3.tfmr.eval()
                with torch.no_grad(), torch.autocast(device_type="cuda", dtype=dtype):
                    val_losses = [
                        speech_loss(model, sample, "cuda").item()
                        for sample in validation[: min(10, len(validation))]
                    ]
                record["validation_loss"] = sum(val_losses) / len(val_losses)
                model.t3.tfmr.save_pretrained(args.output / f"checkpoint-{step}")
            log.write(json.dumps(record) + "\n")
            log.flush()
            print(json.dumps(record), flush=True)


if __name__ == "__main__":
    main()
