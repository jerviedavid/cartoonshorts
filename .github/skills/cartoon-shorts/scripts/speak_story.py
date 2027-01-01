#!/usr/bin/env python3
"""Speak a story line by line and find out when every word is said. Run by studio.py inside the Chatterbox environment.

Every line is cached under a hash of its text, the voice and the delivery, so changing one line only speaks that line again.
Writes <out>/lines.json: [{id, wav, seconds, score, cached, words: [[word, from, to], ...]}]. No network model calls.
"""
import argparse, hashlib, json, re
from pathlib import Path

VERSION = "chatterbox-1"


def clean(word):
    return re.sub(r"[^A-Z']", "", word.upper().replace("\u2019", "'"))


def split_words(text):
    """The words of a text. A dash that stands alone belongs to the word before it."""
    out = []
    for w in text.split():
        if out and not any(c.isalnum() for c in w):
            out[-1] += " " + w
        else:
            out.append(w)
    return out


def sound_of(word, table):
    """How a word is spoken, from story.json "pronounce": {"Xi": "Shee"}. Punctuation round it stays. A spoken form must not hold blanks."""
    core = word.strip(".,?!:;\u2014 ")
    return word.replace(core, table[core], 1) if core in table else word


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--story", required=True)
    p.add_argument("--reference", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--takes", type=int, default=3, help="takes to choose from; the clearest one is kept")
    a = p.parse_args()

    import torch, torchaudio
    from torchaudio.functional import forced_align, merge_tokens, resample

    story = json.loads(Path(a.story).read_text(encoding="utf-8-sig"))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    voice = hashlib.sha1(Path(a.reference).read_bytes()).hexdigest()
    exaggeration = story["voice"].get("exaggeration", 0.5)
    device = "cuda" if torch.cuda.is_available() else "cpu"
    table = story.get("pronounce", {})
    jobs, written = [], {}
    for line in story["lines"]:
        text = " ".join(s["say"] for s in line["shots"] if s.get("say"))
        if text:
            written[line["id"]] = split_words(text)
            text = " ".join(sound_of(w, table) for w in written[line["id"]])
            key = hashlib.sha1(json.dumps([VERSION, text, line.get("take", 0), voice, exaggeration]).encode()).hexdigest()[:16]
            jobs.append((line["id"], text, line.get("take", 0), out / f"{line['id']}_{key}.wav"))
    missing = [j for j in jobs if not j[3].with_suffix(".json").exists()]

    if missing:
        from chatterbox.tts import ChatterboxTTS
        print(f"Speaking {len(missing)} of {len(jobs)} lines on {device}.", flush=True)
        tts = ChatterboxTTS.from_pretrained(device)
        bundle = torchaudio.pipelines.WAV2VEC2_ASR_BASE_960H
        ears, labels = bundle.get_model().to(device), {c: i for i, c in enumerate(bundle.get_labels())}

    def listen(audio, rate, text):
        """When each word is said, and how clearly (0..1)."""
        words = split_words(text)
        target, owner = [], []
        for k, w in enumerate(words):
            if k:
                target.append(labels["|"]); owner.append(-1)
            for c in clean(w):
                target.append(labels[c]); owner.append(k)
        with torch.inference_mode():
            logp = torch.log_softmax(ears(resample(audio, rate, bundle.sample_rate).to(device))[0], -1).cpu()
        path, score = forced_align(logp, torch.tensor([target]), blank=0)
        spans = merge_tokens(path[0], score[0].exp())
        step = audio.shape[-1] / rate / logp.shape[1]
        times = [[w, 1e9, 0.0] for w in words]
        for s, k in zip(spans, owner):
            if k >= 0:
                times[k][1] = min(times[k][1], s.start * step)
                times[k][2] = max(times[k][2], s.end * step)
        return [[w, round(f, 3), round(t, 3)] for w, f, t in times], float(sum(s.score for s in spans) / len(spans))

    for name, text, take, wav in missing:
        best = None
        for n in range(max(1, a.takes)):
            torch.manual_seed(1000 * take + n + 7)
            audio = tts.generate(text, audio_prompt_path=a.reference, exaggeration=exaggeration).cpu()
            loud = (audio[0].abs() > 0.012).nonzero()
            first, last = max(0, int(loud[0]) - tts.sr // 50), min(audio.shape[-1], int(loud[-1]) + tts.sr // 12)
            audio = audio[:, first:last]
            words, score = listen(audio, tts.sr, text)
            rest = audio.shape[-1] / tts.sr - words[-1][2] + words[0][1]  # sound before the first and after the last word is babble
            rank = score - 0.25 * max(0.0, rest - 0.35)
            print(f"  {name} take {n}: {audio.shape[-1] / tts.sr:.2f} s, clarity {score:.2f}, spare {rest:.2f}", flush=True)
            if best is None or rank > best[0]:
                best = (rank, score, audio, words)
        _, score, audio, words = best
        torchaudio.save(str(wav), audio, tts.sr)
        wav.with_suffix(".json").write_text(json.dumps({"seconds": audio.shape[-1] / tts.sr, "score": round(score, 3), "words": words}), encoding="utf-8")

    fresh = {j[0] for j in missing}
    rows = [{"id": n, "wav": w.name, "cached": n not in fresh, **json.loads(w.with_suffix(".json").read_text(encoding="utf-8"))} for n, _, _, w in jobs]
    for r in rows:  # captions and timing use the words as written
        r["words"] = [[w, f, t] for w, (_, f, t) in zip(written[r["id"]], r["words"], strict=True)]
    (out / "lines.json").write_text(json.dumps(rows, indent=1), encoding="utf-8")
    print(f"{sum(r['seconds'] for r in rows):.2f} s of speech, {len(jobs) - len(missing)} lines from the cache.")


if __name__ == "__main__":
    main()
