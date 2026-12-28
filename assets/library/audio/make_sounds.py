#!/usr/bin/env python3
"""Makes the sounds of the library from plain mathematics: no recordings, no licences, the same file every time. Run it again after a change here.
  python assets/library/audio/make_sounds.py"""
import wave
from pathlib import Path
import numpy as np

RATE, HERE = 48000, Path(__file__).resolve().parent
rng = np.random.default_rng(7)


def T(sec): return np.arange(int(sec * RATE)) / RATE
def tone(f, t, k=0.0): return np.sin(2 * np.pi * f * t + k)
def fall(t, speed): return np.exp(-speed * t)
def noise(t): return rng.standard_normal(len(t))
def low(x, f):  # one-pole low pass, applied with an FFT
    s = np.fft.rfft(x); q = np.fft.rfftfreq(len(x), 1 / RATE); return np.fft.irfft(s / (1 + (q / f) ** 4) ** 0.5, len(x))
def band(x, a, b): return low(x, b) - low(x, a)
def at(out, x, sec): k = int(sec * RATE); n = min(len(x), len(out) - k); out[k:k + n] += x[:n]
def rise(t, sec): return np.clip(t / sec, 0, 1)


def pluck(f, sec=0.5):
    t = T(sec); return (tone(f, t) + 0.45 * tone(2 * f, t) * fall(t, 6) + 0.2 * tone(3 * f, t) * fall(t, 12)) * fall(t, 7.5) * rise(t, 0.004)


def door_bell():
    t = T(1.1); return sum(a * tone(f, t) * fall(t, d) for f, a, d in ((1865, 1, 5), (2790, .5, 7), (4710, .25, 11))) * (0.75 + 0.25 * tone(11, t)) * rise(t, .002)
def camera_click():
    out = np.zeros(int(.5 * RATE)); t = T(.03); at(out, band(noise(t), 1500, 9000) * fall(t, 160), 0); at(out, .8 * band(noise(t), 900, 6000) * fall(t, 130), .07); u = T(.4); at(out, .12 * tone(3000 + 6000 * u, u) * fall(u, 5) * rise(u, .02), .08); return out
def oven_whoomp():
    t = T(1.3); return (tone(52 + 40 * fall(t, 9), t) * fall(t, 4) + .5 * low(noise(t), 420) * rise(t, .06) * fall(t, 3)) * rise(t, .01)
def flour_pour():
    t = T(1.7); return band(noise(t), 1800, 7500) * rise(t, .15) * np.clip((1.7 - t) / .5, 0, 1) * (.75 + .25 * low(noise(t), 9) / .02 * .02)
def poof():
    t = T(.6); return low(noise(t), 900) * fall(t, 9) * rise(t, .008)
def siren_chirp():
    t = T(.95); f = 700 + 620 * np.abs(np.sin(np.pi * t / .47)); ph = 2 * np.pi * np.cumsum(f) / RATE; return (np.sin(ph) + .3 * np.sin(2 * ph)) * rise(t, .02) * np.clip((.95 - t) / .15, 0, 1)
def metal_clang():
    t = T(1.0); return sum(a * tone(f, t) * fall(t, d) for f, a, d in ((523, .8, 6), (1187, 1, 7), (2310, .7, 9), (3891, .4, 14))) * rise(t, .001) + .5 * band(noise(t), 1500, 8000) * fall(t, 90)
def lamp_on():
    out = np.zeros(int(1.2 * RATE)); b = T(.05); at(out, band(noise(b), 1000, 8000) * fall(b, 90), 0); at(out, .6 * band(noise(b), 1000, 8000) * fall(b, 90), .09); t = T(1.0); at(out, .22 * (tone(120, t) + .5 * tone(240, t)) * fall(t, 3.5) * rise(t, .05), .1); return out
def hammer_tap():
    t = T(.25); return tone(190, t) * fall(t, 34) + .8 * tone(1240, t) * fall(t, 48) + .5 * band(noise(t), 700, 5000) * fall(t, 95)
def whoosh():
    t = T(.45); return band(noise(t), 400, 3200) * np.sin(np.pi * t / .45) ** 2
def sting():
    out = np.zeros(int(1.5 * RATE)); [at(out, pluck(f, 1.4) * a, d) for f, a, d in ((196, 1, 0), (277.2, .8, 0), (392, .7, 0), (554.4, .5, .02))]; t = T(1.4); at(out, .6 * tone(49, t) * fall(t, 3), 0); return out
def paper_flip():
    t = T(.22); return band(noise(t), 1500, 9000) * np.sin(np.pi * t / .22) ** 1.5
def sneaky_pizzicato():
    """Eight bars of tiptoe music in D minor, 112 beats a minute, made to run in a circle."""
    beat = 60 / 112; n = int(32 * beat * RATE); out = np.zeros(n + RATE); D, F, G, Gs, A, C = 146.83, 174.61, 196.0, 207.65, 220.0, 130.81
    bass = [D, A / 2, D, A / 2, D, F, G, Gs, A, A / 2, A, G, F, D, C, A / 2] * 2
    for k, f in enumerate(bass): at(out, .9 * pluck(f / 1.0, .42), k * beat)
    tune = [(0.5, 587), (1.5, 698), (2.5, 659), (3, 587), (3.5, 440), (4.5, 587), (5.5, 698), (6.5, 784), (7, 831), (7.5, 880), (8.5, 880), (9.5, 784), (10.5, 698), (11, 659), (11.5, 587), (12.5, 698), (13.5, 587), (14.5, 554), (15, 440)]
    for bar in (0, 16):
        for b, f in tune: at(out, .34 * pluck(f if bar == 0 or b < 8 else f * .5, .3), (bar + b) * beat)
    for k in range(64): t = T(.05); at(out, (.05 if k % 2 else .025) * band(noise(t), 5000, 12000) * fall(t, 80), k * beat / 2)
    out[:RATE] += out[n:]; return out[:n]


for make in (door_bell, camera_click, oven_whoomp, flour_pour, poof, siren_chirp, metal_clang, lamp_on, hammer_tap, whoosh, sting, paper_flip, sneaky_pizzicato):
    x = make(); x = x / np.abs(x).max() * .9
    if make is not sneaky_pizzicato: x[-480:] *= np.linspace(1, 0, 480)
    with wave.open(str(HERE / f"{make.__name__}.wav"), "wb") as f:
        f.setnchannels(1); f.setsampwidth(2); f.setframerate(RATE); f.writeframes((x * 32767).astype("<i2").tobytes())
    print(f"{make.__name__:<18} {len(x) / RATE:.2f} s")
