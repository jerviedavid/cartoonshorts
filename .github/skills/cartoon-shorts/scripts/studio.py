#!/usr/bin/env python3
"""The studio around short.py: narration, timing, asset library, final mix, checks and report. Everything here is plain local code.

A story is a folder films/<id>/ with story.json (what is said, shot by shot), storyboard.json (what is seen) and <id>.cpp (the scene).
  studio.py find [words] [--type character]   search the asset library: do this before making anything new
  studio.py library                           check the asset manifest: files there, ids unique, fingerprints up to date
  studio.py voice  <story folder>             speak the changed lines, then do "time"
  studio.py time   <story folder>             lay the lines out: narration.wav, <id>_timing.txt, captions, subtitles.srt, times in storyboard.json
  studio.py report <story folder>             write production_report.md again from the finished film
  studio.py finish <story folder>             mix voice, sounds and music under the finished film, check it, write sheet, manifest and report
"""
import argparse, hashlib, json, os, re, subprocess, sys, tempfile, wave
from pathlib import Path

from speak_story import split_words

HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[3]
LIBRARY = PROJECT / "assets" / "library"
MANIFEST = LIBRARY / "asset_manifest.json"
FPS, RATE = 30, 48000
FIELDS = ("asset_id", "asset_type", "name", "description", "file_path", "tags", "style", "compatible_animations", "dependencies", "created_at", "source_story", "reusable", "version", "hash")


def stop(text):
    sys.exit("\n" + text + "\n")


def load(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def save(path, data):
    Path(path).write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


def run(*cmd, **kw):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True, encoding="utf-8", errors="replace", **kw)
    if r.returncode:
        stop(f"{cmd[0]} failed:\n{(r.stderr or r.stdout)[-2000:]}")
    return r


def fingerprint(path):
    """The same on every system: line ends do not count in text files."""
    data = Path(path).read_bytes()
    return hashlib.sha1(data if Path(path).suffix in (".wav", ".png") else data.replace(b"\r\n", b"\n")).hexdigest()[:12]


# ---------------------------------------------------------------- library
def assets():
    return load(MANIFEST)["assets"]


def cmd_find(a):
    words = [w.lower().rstrip("s") for w in a.words]
    rows = []
    for q in assets():
        if a.type and q["asset_type"] != a.type:
            continue
        name = (q["asset_id"] + " " + q["name"] + " " + " ".join(q["tags"] + q.get("aliases", []))).lower()
        text = (q["description"] + " " + " ".join(q["compatible_animations"])).lower()
        score = sum(3 * (w in name) + (w in text) for w in words)
        if score or not words:
            rows.append((score, q))
    for score, q in sorted(rows, key=lambda r: (-r[0], r[1]["asset_id"])):
        print(f"{q['asset_id']:<30} {q['asset_type']:<12} {q['file_path']}\n{'':<31}{q['description']}")
    if not rows:
        print("Nothing fits. Make a new asset and add it to asset_manifest.json.")


def cmd_library(a):
    book = load(MANIFEST)
    bad, seen, changed = [], set(), 0
    for q in book["assets"]:
        name = q.get("asset_id", "?")
        bad += [f"{name}: no {f}" for f in FIELDS if f != "hash" and f not in q]
        if name in seen:
            bad.append(f"{name}: twice in the manifest")
        seen.add(name)
        path = PROJECT / q["file_path"]
        if not path.is_file():
            bad.append(f"{name}: there is no {q['file_path']}")
            continue
        now = fingerprint(path)
        if q.get("hash") != now:
            q["hash"], changed = now, changed + 1
    known = {q["file_path"] for q in book["assets"]}
    for p in LIBRARY.rglob("*"):
        if p.suffix in (".h", ".wav") and p.relative_to(PROJECT).as_posix() not in known:
            bad.append(f"{p.relative_to(PROJECT).as_posix()}: not in the manifest")
    for q in book["assets"]:
        bad += [f"{q['asset_id']}: depends on {d}, which does not exist" for d in q.get("dependencies", []) if d not in seen]
    if bad:
        stop("The library needs attention:\n  " + "\n  ".join(bad))
    if changed:
        save(MANIFEST, book)
    print(f"{len(seen)} assets, all there. {changed} fingerprints updated.")


# ---------------------------------------------------------------- voice and time
def read_wav(path, tempo=1.0):
    import numpy as np
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", str(path), *(["-af", f"atempo={tempo}"] if tempo != 1 else []), "-ar", str(RATE), "-ac", "1", "-f", "f32le", "-"], capture_output=True)
    if raw.returncode:
        stop(raw.stderr.decode(errors="replace"))
    return np.frombuffer(raw.stdout, dtype=np.float32).copy()


def write_wav(path, x):
    import numpy as np
    x = np.atleast_2d(x)
    with wave.open(str(path), "wb") as f:
        f.setnchannels(x.shape[0]); f.setsampwidth(2); f.setframerate(RATE)
        f.writeframes((np.clip(x.T, -1, 1) * 32767).astype("<i2").tobytes())


def cmd_voice(a):
    folder = Path(a.story).resolve()
    env = Path(os.environ.get("CHATTERBOX_ENV", PROJECT / "chatterbox-env"))
    python = env / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
    voice = Path(a.reference or os.environ.get("CARTOON_VOICE") or PROJECT / "assets/narration_voice/zd3.wav")
    if not python.is_file():
        stop(f"No Chatterbox Python at {python}. Set CHATTERBOX_ENV to its folder.")
    if not voice.is_file():
        stop(f"No voice reference at {voice}. Use --reference or set CARTOON_VOICE.")
    r = subprocess.run([str(python), str(HERE / "speak_story.py"), "--story", str(folder / "story.json"), "--reference", str(voice), "--out", str(folder / "out/voice")], stderr=subprocess.PIPE, text=True, encoding="utf-8", errors="replace")
    if r.returncode:
        stop("The narration failed:\n" + r.stderr[-1500:])
    cmd_time(a)


def stamp(t):
    ms = round(t * 1000)
    return f"{ms // 3600000:02d}:{ms // 60000 % 60:02d}:{ms // 1000 % 60:02d},{ms % 1000:03d}"


def groups(words, cuts=(), most=15):
    """Captions of one or two words. A sentence end, a pause or a new shot (cuts: when the first words of the shots start) always starts a new one."""
    out = []
    for w, f, t in words:
        w = w.rstrip(" \u2014\u2013-")
        last = out[-1] if out else None
        if last and len(last[0].split()) < 2 and len(last[0]) + 1 + len(w) <= most and last[0][-1] not in ".,?!" and f - last[2] < 0.25 and f not in cuts:
            last[0] += " " + w; last[2] = t
        else:
            out.append([w, f, t])
    for k, g in enumerate(out):  # no gaps, except in a real pause
        nxt = out[k + 1][1] if k + 1 < len(out) else g[2] + 0.35
        g[2] = nxt if nxt - g[2] < 0.6 else g[2] + 0.3
    return out


def cmd_time(a):
    import numpy as np
    folder = Path(a.story).resolve()
    story = load(folder / "story.json")
    name, v = story["id"], story["voice"]
    spoken = {r["id"]: r for r in load(folder / "out/voice/lines.json")}
    tempo, sound, words, starts, t = v.get("tempo", 1.0), [], [], [], 0.0
    lead = v.get("lead", 0.12)
    sound.append(np.zeros(int(lead * RATE), np.float32)); t = lead
    for line in story["lines"]:
        row = spoken[line["id"]]
        x = read_wav(folder / "out/voice" / row["wav"], tempo)
        said = iter(row["words"])
        for shot in line["shots"]:
            mine = [next(said) for _ in split_words(shot.get("say", ""))]
            starts.append((shot["shot"], t + mine[0][1] / tempo))
            words += [(w, t + f / tempo, t + e / tempo) for w, f, e in mine]
        gap = line.get("gap", v.get("gap", 0.16))
        sound += [x, np.zeros(int(gap * RATE), np.float32)]
        t += len(x) / RATE + int(gap * RATE) / RATE
    end = words[-1][2] + v.get("tail", 1.4)
    film = np.concatenate(sound)
    film = np.pad(film, (0, max(0, int(end * RATE) - len(film))))[: int(end * RATE)]
    film *= 0.89 / max(1e-6, float(np.abs(film).max()))
    write_wav(folder / "narration.wav", film)

    cuts = [0] + [round((s - 0.1) * FPS) for _, s in starts[1:]] + [round(end * FPS)]
    rows = [(n, cuts[k] / FPS, cuts[k + 1] / FPS) for k, (n, _) in enumerate(starts)]
    timing = [f"# Written by studio.py time from the spoken words. Do not edit: change story.json. {name}.cpp"] + [f"{n:<12} {e - f:.4f} 1" for n, f, e in rows]
    (folder / f"{name}_timing.txt").write_text("\n".join(timing) + "\n", encoding="utf-8")
    caps = groups(words, {s for _, s in starts})
    for _, f, _ in rows[1:]:  # a caption never hangs over a cut: the first word of a shot comes with its picture
        k = min(range(len(caps)), key=lambda i: abs(caps[i][1] - f))
        if 0 < caps[k][1] - f < 0.2:
            caps[k][1] = f
            if k and caps[k - 1][2] > f:
                caps[k - 1][2] = f
    (folder / "captions.inc").write_text("// Written by studio.py time.\n" + "\n".join("{%s, %.3f, %.3f}," % (json.dumps(w), f, e) for w, f, e in caps) + "\n", encoding="utf-8")
    (folder / "subtitles.srt").write_text("\n".join(f"{k + 1}\n{stamp(f)} --> {stamp(e)}\n{w}\n" for k, (w, f, e) in enumerate(caps)), encoding="utf-8")
    board = folder / "storyboard.json"
    if board.exists():
        b, said = load(board), {s["shot"]: s.get("say", "") for l in story["lines"] for s in l["shots"]}
        known = {s["scene_id"]: s for s in b["scenes"]}
        if set(known) != set(said):
            stop(f"storyboard.json and story.json name different shots: {sorted(set(known) ^ set(said))}")
        b["scenes"] = [{**known[n], "start": round(f, 3), "end": round(e, 3), "narration": said[n], "subtitles": [w for w, cf, _ in caps if f <= cf + 0.001 < e]} for n, f, e in rows]
        b["duration"] = round(rows[-1][2], 3)
        save(board, b)
    for n, f, e in rows:
        inside = " ".join(f"{w}@{s - f:.2f}" for w, s, _ in words if f <= s + 0.05 < e)
        print(f"{n:<10} {f:6.2f}  {e - f:5.2f} s   {inside}")
    print(f"\n{rows[-1][2]:.2f} s, {len(rows)} shots, {len(words)} words.")
    lo, hi = limits(story)
    if not lo <= rows[-1][2] < hi:
        stop(f"The film has to last {lo} to {hi} seconds: change the text or voice.tempo.")


# ---------------------------------------------------------------- finish
def mix(folder, story, rows, length):
    """Voice on top, sounds where the story puts them, music under it that steps back while somebody speaks."""
    import numpy as np
    n = int(length * RATE)
    voice = np.zeros(n, np.float32); x = read_wav(folder / "narration.wav")[:n]; voice[: len(x)] = x
    book = {q["asset_id"]: PROJECT / q["file_path"] for q in assets()}
    at, bed = {r[0]: r[1] for r in rows}, np.zeros(n, np.float32)
    for s in story.get("sounds", []):
        x = read_wav(book[s["asset"]]) * 10 ** (s.get("gain", -10) / 20)
        k = max(0, int((at[s["shot"]] + s.get("at", 0)) * RATE)); x = x[: max(0, n - k)]
        bed[k: k + len(x)] += x
    if story.get("music"):
        m = read_wav(book[story["music"]["asset"]]); m = np.tile(m, n // len(m) + 1)[:n] * 10 ** (story["music"].get("gain", -20) / 20)
        hop = RATE // 50
        level = np.array([np.sqrt(np.mean(voice[i:i + hop] ** 2)) for i in range(0, n, hop)])
        talk = np.convolve((level > 0.02).astype(float), np.ones(15) / 15, "same")
        m *= np.interp(np.arange(n), np.arange(len(talk)) * hop, 1 - 0.45 * talk)
        m[-RATE:] *= np.linspace(1, 0, RATE)
        bed += m
    return voice + bed


def limits(story):
    """Allowed film length in seconds: story.json "length": [from, to], default 40 to 60."""
    return story.get("length", [40, 60])


def check_film(path, length, allowed=(40, 60)):
    """Facts about the finished file. Returns (facts, problems)."""
    info = json.loads(run("ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", path).stdout)
    v = next(s for s in info["streams"] if s["codec_type"] == "video"); au = next((s for s in info["streams"] if s["codec_type"] == "audio"), None)
    r = run("ffmpeg", "-hide_banner", "-nostats", "-i", path, "-vf", "blackdetect=d=0.05:pic_th=0.97,freezedetect=n=0.0004:d=0.5", "-af", "ebur128=peak=true", "-f", "null", "-").stderr
    black = re.findall(r"black_start:([\d.]+)", r); frozen = re.findall(r"freeze_start: ([\d.]+)", r)
    loud = re.findall(r"I:\s+(-?[\d.]+) LUFS", r); peak = re.findall(r"Peak:\s+(-?[\d.]+) dBFS", r)
    facts = {"seconds": round(float(info["format"]["duration"]), 3), "size": f"{v['width']}x{v['height']}", "fps": v["r_frame_rate"], "video": v["codec_name"], "pixels": v["pix_fmt"], "audio": au and au["codec_name"], "frames": int(v.get("nb_frames", 0)), "loudness_lufs": float(loud[-1]) if loud else None, "true_peak_db": float(peak[-1]) if peak else None, "black_at": black, "frozen_at": frozen, "megabytes": round(int(info["format"]["size"]) / 1e6, 1)}
    want = {"size": "1080x1920", "fps": "30/1", "video": "h264", "audio": "aac"}
    bad = [f"{k} is {facts[k]}, not {w}" for k, w in want.items() if facts[k] != w]
    if not allowed[0] <= facts["seconds"] <= allowed[1]:
        bad.append(f"it lasts {facts['seconds']} s")
    if abs(facts["seconds"] - length) > 0.1:
        bad.append(f"it lasts {facts['seconds']} s, the storyboard {length} s")
    if black:
        bad.append(f"black frames at {black}")
    if frozen:
        bad.append(f"nothing moves at {frozen}")
    if facts["true_peak_db"] is None or facts["true_peak_db"] > -0.5:
        bad.append(f"sound peaks at {facts['true_peak_db']} dB")
    return facts, bad


def placements(story, board):
    """Asset id -> every shot it is placed in. What an asset is built from (its dependencies) is listed with no shot of its own."""
    book, used = {q["asset_id"]: q for q in assets()}, {}
    for s in board["scenes"]:
        for i in [s["environment_id"], *[c["asset_id"] for c in s.get("characters", [])], *s.get("props", []), *s.get("effects", [])]:
            used.setdefault(i, []).append(s["scene_id"])
    for s in story.get("sounds", []) + ([dict(story["music"], shot="all")] if story.get("music") else []):
        used.setdefault(s["asset"], []).append(s["shot"])
    lost = [i for i in used if i not in book]
    if lost:
        stop(f"Not in the asset manifest: {', '.join(lost)}")
    todo = list(used)
    while todo:
        for d in book[todo.pop()].get("dependencies", []):
            if d not in used:
                used[d] = []; todo.append(d)
    return book, used


def write_report(folder, story, board, facts, bad):
    name, out, final = story["id"], folder / "out" / story["id"], folder / "out" / f"{story['id']}_final.mp4"
    book, used = placements(story, board)
    new = sorted(i for i in used if book[i]["source_story"] == name)
    old = sorted(set(used) - set(new))
    placed, own = sum(len(v) for v in used.values()), story.get("film_assets", [])
    again = placed - sum(1 for v in used.values() if v)
    speech = load(folder / "out/voice/lines.json")
    shots = sorted((out / "shots").glob("[0-9][0-9]_*.mp4"))
    spent = [float(p.read_text()) for p in (out / "shots/.keys").glob("*.seconds")]
    acts = len({s["scene"] for s in board["scenes"] if "scene" in s})
    lines = [f"# Production report: {story['title']}", "", f"- Film: `{final.relative_to(PROJECT).as_posix()}`", f"- Duration: {facts['seconds']} s, {f'{acts} scenes, ' if acts else ''}{len(board['scenes'])} shots, {facts['size']}, {facts['fps'].split('/')[0]} fps, {facts['video']} + {facts['audio']}, {facts['megabytes']} MB",
             f"- Sound: {facts['loudness_lufs']} LUFS, true peak {facts['true_peak_db']} dB", f"- Checks: {'all passed' if not bad else 'PROBLEMS: ' + '; '.join(bad)}", "",
             "## Assets", "", f"- Reused from the library, made before this film ({len(old)}): {', '.join(old) or 'none'}", f"- New reusable assets, now in the library ({len(new)}): {', '.join(new) or 'none'}", f"- Only for this film, not in the library ({len(own)}): {'; '.join(own) or 'none'}",
             f"- Share of the {len(used)} library assets in this film that already existed: {100 * len(old) / len(used):.0f} %", f"- Repeated placements inside this film: {again} (an asset shown again in a later shot; this is not reuse from the library)", "",
             "## Cost", "", "- Paid AI calls by the pipeline: 0. Speech and word timing run on local models; everything else is plain code.", "- Story, storyboard and scene code were written by the coding agent; its tokens are not visible to this script.",
             f"- Speech lines from the cache in the last run: {sum(r['cached'] for r in speech)} of {len(speech)}", f"- Shot files in place: {len(shots)} of {len(board['scenes'])}", *([f"- Render time of the shots in place: {sum(spent):.0f} s"] if spent else [])]
    if story.get("notes"):
        lines += ["", "## Notes", "", *[f"- {n}" for n in story["notes"]]]
    (folder / "production_report.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return book, used, new


def cmd_report(a):
    """Only the report, from the finished film as it is."""
    folder = Path(a.story).resolve()
    story, board = load(folder / "story.json"), load(folder / "storyboard.json")
    facts, bad = check_film(folder / "out" / f"{story['id']}_final.mp4", board["duration"], limits(story))
    write_report(folder, story, board, facts, bad)
    print(folder / "production_report.md")


def cmd_finish(a):
    folder = Path(a.story).resolve()
    story, board = load(folder / "story.json"), load(folder / "storyboard.json")
    name = story["id"]
    silent, final = folder / "out" / name / f"{name}.mp4", folder / "out" / f"{name}_final.mp4"
    if not silent.exists():
        stop(f"There is no film yet: short.py film {folder / (name + '.cpp')}")
    placements(story, board)
    rows, length = [(s["scene_id"], s["start"], s["end"]) for s in board["scenes"]], board["duration"]
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as tmp:
        write_wav(Path(tmp) / "mix.wav", mix(folder, story, rows, length) * 0.7)
        run("ffmpeg", "-v", "error", "-y", "-i", silent, "-i", Path(tmp) / "mix.wav", "-map", "0:v:0", "-map", "1:a:0", "-c:v", "copy", "-af", f"loudnorm=I=-15:TP=-1.5:LRA=11,aresample={RATE}", "-c:a", "aac", "-b:a", "192k", "-t", f"{length:.4f}", "-movflags", "+faststart", final)
    facts, bad = check_film(final, length, limits(story))
    run(sys.executable, HERE / "short.py", "sheet", final, "--every", "1.0", "--cols", "10")
    book, used, new = write_report(folder, story, board, facts, bad)
    save(folder / "asset_manifest.json", {"story_id": name, "assets": [{"asset_id": i, "version": book[i]["version"], "hash": book[i].get("hash"), "status": "new reusable" if i in new else "reused from library", "used_in": used[i]} for i in sorted(used)], "film_specific": story.get("film_assets", [])})
    print(json.dumps(facts, indent=1)); print(final)
    if bad:
        stop("Problems:\n  " + "\n  ".join(bad))


def main():
    p = argparse.ArgumentParser(prog="studio.py", description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    q = sub.add_parser("find"); q.add_argument("words", nargs="*"); q.add_argument("--type"); q.set_defaults(fn=cmd_find)
    sub.add_parser("library").set_defaults(fn=cmd_library)
    q = sub.add_parser("voice"); q.add_argument("story"); q.add_argument("--reference"); q.set_defaults(fn=cmd_voice)
    for n, f in (("time", cmd_time), ("finish", cmd_finish), ("report", cmd_report)):
        q = sub.add_parser(n); q.add_argument("story"); q.set_defaults(fn=f)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
