// environment.flat_washington: 2D US Capitol, White House and a press briefing backdrop. Simplified for illustration.
#pragma once
#include "../props/flat_flags.h"

namespace lib {
inline void columns(Canvas& c, double x0, double x1, double y0, double y1, int n, Rgba stone, Rgba ink) {
  for (int i = 0; i < n; i++) { const double x = lerp(x0, x1, n > 1 ? i / (n - 1.) : 0.5); c.fillStyle(rgba(ink, 0.45)); c.fillRect(x - 11, y0, 22, y1 - y0); c.beginPath(); c.rect(x - 6, y0, 12, y1 - y0); paint(c, bothInk(stone, ink, 3)); }
}
inline void usCapitol(Canvas& c, double x, double base, double s, Rgba stone = "#eef0f4", Rgba ink = "#1b2033") {
  c.save(); c.translate(x, base); c.scale(s, s);
  for (int side : {-1, 1}) { c.beginPath(); c.rect(side * 230 - 130, -130, 260, 130); paint(c, bothInk(stone, ink, 5)); columns(c, side * 230 - 104, side * 230 + 104, -106, -18, 8, stone, ink); poly(c, {{side * 230 - 138, -130}, {side * 230 + 138.0, -130}, {side * 230 + 120.0, -160}, {side * 230 - 120.0, -160}}); paint(c, bothInk(stone, ink, 5)); }
  c.beginPath(); c.rect(-122, -168, 244, 168); paint(c, bothInk(stone, ink, 5)); columns(c, -92, 92, -130, -18, 7, stone, ink);
  poly(c, {{-132, -168}, {0, -224}, {132, -168}}); paint(c, bothInk(stone, ink, 5));
  c.beginPath(); c.rect(-108, -262, 216, 72); paint(c, bothInk(stone, ink, 5)); columns(c, -90, 90, -254, -198, 9, stone, ink);
  curve(c, {{-92, -262, 1}, {-84, -350}, {-40, -398}, {0, -408}, {40, -398}, {84, -350}, {92, -262, 1}}); paint(c, bothInk(stone, ink, 5));
  for (int i = -2; i <= 2; i++) line(c, {{i * 34.0, -262}, {i * 30.0, -352}, {i * 8.0, -406}}, rgba(ink, 0.35), 3);
  c.beginPath(); c.rect(-22, -448, 44, 42); paint(c, bothInk(stone, ink, 5)); line(c, {{0, -448}, {0, -492}}, ink, 7, false);
  for (int i = 0; i < 4; i++) { c.beginPath(); c.rect(-150 - i * 30, -18 + i * 10, 300 + i * 60, 10); paint(c, bothInk(stone, ink, 3)); }
  c.restore();
}
inline void whiteHouse(Canvas& c, double x, double base, double s, Rgba stone = "#f4f3ee", Rgba ink = "#1b2033") {
  c.save(); c.translate(x, base); c.scale(s, s);
  c.beginPath(); c.rect(-260, -170, 520, 170); paint(c, bothInk(stone, ink, 5));
  for (int r = 0; r < 2; r++) for (int i = 0; i < 12; i++) { if (i >= 4 && i <= 7) continue; c.beginPath(); c.rect(-240 + i * 42, -142 + r * 70, 22, 40); paint(c, bothInk("#51698f", ink, 3)); }
  columns(c, -74, 74, -150, -10, 6, stone, ink);
  poly(c, {{-100, -166}, {0, -222}, {100, -166}}); paint(c, bothInk(stone, ink, 5));
  c.beginPath(); c.rect(-270, -184, 540, 18); paint(c, bothInk(stone, ink, 4)); line(c, {{0, -222}, {0, -284}}, ink, 6, false);
  c.fillStyle("#c22a36"); c.fillRect(2, -284, 50, 30);
  c.restore();
}
/** Blue press room wall with a plain globe motif, side curtains and a floor. */
inline void pressRoom(Canvas& c, double t) {
  backdrop(c, "#122046", "#2c4b8c");
  glow(c, 540, 560, 760, "#6f97e0", 0.55);
  c.strokeStyle("rgba(255,255,255,.13)"); c.lineWidth(5);
  c.beginPath(); c.arc(540, 520, 360, 0, 2 * PI); c.stroke();
  for (int i = 0; i < 5; i++) { c.beginPath(); c.ellipse(540, 520, 360 * std::fabs(std::cos(i * PI / 5 + t * 0.15)) + 1, 360, 0, 0, 2 * PI); c.stroke(); }
  for (int i = -2; i <= 2; i++) line(c, {{540 - 360 * std::cos(i * 0.5), 520 + 360 * std::sin(i * 0.5)}, {540 + 360 * std::cos(i * 0.5), 520 + 360 * std::sin(i * 0.5)}}, "rgba(255,255,255,.13)", 5, false);
  for (int side : {0, 1}) for (int i = 0; i < 3; i++) {
    const double x = side ? 1080 - i * 62 : i * 62;
    curve(c, {{x - 40, -40, 1}, {x + 40, -40, 1}, {x + 30, 800}, {x + 44, 1560, 1}, {x - 44, 1560, 1}, {x - 30, 800}}); paint(c, bothInk(i % 2 ? "#7a2230" : "#8d2a3a", "#1b2033", 5));
  }
  c.beginPath(); c.rect(-100, 1540, 1280, 500); paint(c, bothInk("#1a2447", "#1b2033", 6));
}
}  // namespace lib
