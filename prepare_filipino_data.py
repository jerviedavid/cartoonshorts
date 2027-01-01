"""Prepare only the FLEURS Filipino training split for Chatterbox."""

import csv
import io
import sys
from pathlib import Path

if sys.platform == "win32":
    import truststore

    truststore.inject_into_ssl()

import librosa
import numpy as np
import soundfile as sf
from datasets import Audio, load_dataset
from tqdm import tqdm


ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "data" / "fil_ph"
SAMPLE_RATE = 24_000


def main():
    dataset = load_dataset(
        "google/fleurs",
        "fil_ph",
        data_files={"train": "parquet-data/fil_ph/train-00000-of-00001.parquet"},
        split="train",
        streaming=False,
        trust_remote_code=True,
        verification_mode="no_checks",
    ).cast_column("audio", Audio(decode=False))

    wav_dir = OUTPUT / "wavs"
    wav_dir.mkdir(parents=True, exist_ok=True)
    metadata = OUTPUT / "metadata.csv"
    fields = ["file_name", "transcription", "duration_seconds", "language_id"]
    existing = {}
    if metadata.exists():
        with metadata.open(encoding="utf-8", newline="") as previous:
            reader = csv.DictReader(previous)
            if reader.fieldnames != fields:
                raise ValueError(f"Unexpected metadata format in {metadata}")
            for row in reader:
                name = row["file_name"]
                if name in existing:
                    raise ValueError(f"Duplicate metadata entry: {name}")
                existing[name] = row
    kept = 0
    skipped = 0
    seen = set()
    with metadata.open("a" if metadata.exists() else "x", encoding="utf-8", newline="") as output:
        writer = csv.DictWriter(output, fieldnames=fields)
        if not existing and output.tell() == 0:
            writer.writeheader()
        for index, row in enumerate(tqdm(dataset, desc="Preparing Filipino audio")):
            transcription = row["raw_transcription"]
            audio = row["audio"]
            if not isinstance(transcription, str) or not transcription.strip() or not audio:
                skipped += 1
                continue
            try:
                source = io.BytesIO(audio["bytes"]) if audio.get("bytes") else audio["path"]
                samples, rate = sf.read(source, dtype="float32", always_2d=True)
            except (OSError, RuntimeError, ValueError, TypeError) as error:
                print(f"Skipping corrupt audio at row {index}: {error}")
                skipped += 1
                continue
            if not len(samples) or rate <= 0 or not np.isfinite(samples).all():
                skipped += 1
                continue
            duration = len(samples) / rate
            if not 1.5 <= duration <= 15.0:
                skipped += 1
                continue
            mono = samples.mean(axis=1)
            if not np.any(mono):
                skipped += 1
                continue
            if rate != SAMPLE_RATE:
                mono = librosa.resample(mono, orig_sr=rate, target_sr=SAMPLE_RATE)
            filename = f"wavs\\{index:06d}.wav"
            wav_path = OUTPUT / filename
            seen.add(filename)
            if wav_path.exists():
                info = sf.info(wav_path)
                if (info.samplerate, info.channels, info.subtype, info.frames) != (
                    SAMPLE_RATE, 1, "PCM_16", len(mono)
                ):
                    raise ValueError(f"Existing audio does not match the dataset: {wav_path}")
                previous_audio, _ = sf.read(wav_path, dtype="float32")
                if np.max(np.abs(previous_audio - np.clip(mono, -1, 1))) > 2 / 32768:
                    raise ValueError(f"Existing audio does not match the dataset: {wav_path}")
            else:
                if filename in existing:
                    raise FileNotFoundError(f"Metadata references missing audio: {wav_path}")
                sf.write(wav_path, mono, SAMPLE_RATE, subtype="PCM_16")
            if filename in existing:
                previous = existing[filename]
                if (
                    previous["transcription"] != transcription
                    or previous["language_id"] != "ms"
                    or abs(float(previous["duration_seconds"]) - len(mono) / SAMPLE_RATE) > 1e-6
                ):
                    raise ValueError(f"Existing metadata does not match the dataset: {filename}")
                kept += 1
                continue
            writer.writerow(
                {
                    "file_name": filename,
                    "transcription": transcription,
                    "duration_seconds": len(mono) / SAMPLE_RATE,
                    "language_id": "ms",
                }
            )
            output.flush()
            kept += 1
    unknown = existing.keys() - seen
    if unknown:
        raise ValueError(f"Existing metadata contains {len(unknown)} entries not present in the dataset")
    if not kept:
        raise RuntimeError(f"No valid samples were written; inspect {metadata}")
    print(f"Prepared {kept} samples; skipped {skipped}. Metadata: {metadata}")


if __name__ == "__main__":
    main()
