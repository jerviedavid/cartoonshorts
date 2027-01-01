// environment.flat_interiors: 2D Havana flat during a blackout and a pharmacy with near-empty shelves.
#pragma once
#include "flat_havana.h"

namespace lib {
/** Living room with a window onto the city. power 1 = lamp on, 0 = blackout. */
inline void blackoutRoom(Canvas& c, double t, double power) {
  const Rgba wall = mixHex("#1b2140", "#e0b98a", power);
  backdrop(c, mixHex(wall, "#000000", 0.25), wall);
  c.save(); c.beginPath(); c.rect(190, 260, 700, 640); c.clip();
  skyAt(c, t, Hour::Night, 900); oldTown(c, t, 900, Hour::Night, 0.5 * power, 5, 1.1); c.restore();
  c.beginPath(); c.rect(190, 260, 700, 640); paint(c, strokeInk(mixHex("#2b2436", "#8a5a38", power), 34)); c.beginPath(); c.rect(172, 242, 736, 676); paint(c, strokeInk("#1b2033", 6));
  line(c, {{540, 260}, {540, 900}}, mixHex("#2b2436", "#8a5a38", power), 22, false); line(c, {{190, 560}, {890, 560}}, mixHex("#2b2436", "#8a5a38", power), 22, false);
  line(c, {{540, -40}, {540, 150}}, "#1b2033", 8, false);
  if (power > 0.05) glow(c, 540, 200, 560, "#ffd27a", 0.6 * power);
  curve(c, {{488, 190, 1}, {510, 150}, {570, 150}, {592, 190, 1}}); paint(c, bothInk("#55606e", "#1b2033", 5));
  ell(c, 540, 208, 26, 30, 0, bothInk(mixHex("#5a6075", "#fff0ae", power), "#1b2033", 5));
  c.beginPath(); c.rect(-100, 1500, 1280, 500); paint(c, bothInk(mixHex("#141829", "#8d6240", power), "#1b2033", 6));
}
/** Green pharmacy wall, shelves with a few lonely bottles, a sign with a green cross. */
inline void pharmacyRoom(Canvas& c, double t) {
  backdrop(c, "#bfe0d2", "#8fc2b1");
  for (int y = 0; y < 1920; y += 96) line(c, {{-20, (double)y}, {1100, (double)y}}, "rgba(40,90,80,.16)", 3, false);
  for (int x = 0; x < 1100; x += 96) line(c, {{(double)x, 0}, {(double)x, 1920}}, "rgba(40,90,80,.16)", 3, false);
  c.beginPath(); c.roundRect(250, 240, 580, 116, 20); paint(c, bothInk("#f4f6ee", "#1b2033", 7));
  words(c, "FARMACIA", 572, 302, 84, "#1f6f4f");
  c.fillStyle("#2f9a66"); c.fillRect(286, 282, 66, 24); c.fillRect(307, 261, 24, 66);
  c.beginPath(); c.rect(70, 420, 940, 760); paint(c, bothInk("#a97c52", "#1b2033", 8));
  c.beginPath(); c.rect(96, 446, 888, 708); paint(c, bothInk("#6f4d35", "#1b2033", 5));
  for (int r = 0; r < 4; r++) {
    const double y = 620 + r * 170;
    c.beginPath(); c.rect(86, y, 908, 26); paint(c, bothInk("#c39a6b", "#1b2033", 5));
    for (int i = 0; i < 9; i++) {
      const double x = 150 + i * 98, k = rnd(r * 11 + i);
      if (k < 0.74) { c.setLineDash({10, 12}); c.beginPath(); c.roundRect(x - 26, y - 82, 52, 78, 10); paint(c, strokeInk("rgba(244,240,220,.32)", 4)); c.setLineDash({}); continue; }
      const char* col = k < 0.82 ? "#d4643f" : k < 0.92 ? "#e8e2cf" : "#5c86c4";
      c.beginPath(); c.roundRect(x - 26, y - 82, 52, 80, 10); paint(c, bothInk(col, "#1b2033", 5));
      c.beginPath(); c.rect(x - 15, y - 102, 30, 20); paint(c, bothInk("#f4f6ee", "#1b2033", 4));
      c.fillStyle("#f4f6ee"); c.fillRect(x - 20, y - 56, 40, 28); c.fillStyle("#2f9a66"); c.fillRect(x - 10, y - 45, 20, 6); c.fillRect(x - 3, y - 52, 6, 20);
    }
  }
}
inline void counter(Canvas& c, double top) {
  c.beginPath(); c.rect(-100, top, 1280, 700); paint(c, bothInk("#8a5f40", "#1b2033", 8));
  c.beginPath(); c.rect(-100, top - 10, 1280, 44); paint(c, bothInk("#d9b584", "#1b2033", 7));
  for (int i = 0; i < 5; i++) { c.beginPath(); c.roundRect(20 + i * 220, top + 90, 170, 420, 16); paint(c, strokeInk("rgba(27,32,51,.45)", 6)); }
}
}  // namespace lib
