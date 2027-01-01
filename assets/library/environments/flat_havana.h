// environment.flat_havana: 2D Havana waterfront. Skies, sea, old town skyline with the Capitolio dome, palms,
// the Malecon sea wall, harbour cranes, a patrol ship and a street. Simplified for illustration.
#pragma once
#include "../props/flat_flags.h"

namespace lib {
enum class Hour { Night, Dawn, Day };

inline void stars(Canvas& c, double t, int n, double yMax) {
  for (int i = 0; i < n; i++) ell(c, rnd(i) * 1080, rnd(i + 70) * yMax, 2.6, 2.6, 0, fillInk(Rgba(1, 1, 0.92f, (float)(0.35 + 0.55 * std::fabs(std::sin(t * 2 + i))))));
}
inline void cloud2d(Canvas& c, double x, double y, double s, Rgba col) {
  curve(c, {{x - 150 * s, y + 20 * s, 1}, {x - 110 * s, y - 20 * s}, {x - 44 * s, y - 24 * s}, {x - 10 * s, y - 58 * s}, {x + 52 * s, y - 52 * s}, {x + 84 * s, y - 18 * s}, {x + 142 * s, y - 8 * s}, {x + 160 * s, y + 20 * s, 1}}); paint(c, fillInk(col));
}
inline void skyAt(Canvas& c, double t, Hour h, double horizon) {
  if (h == Hour::Night) { backdrop(c, "#0b1030", "#25325f", 0, horizon); stars(c, t, 70, horizon * 0.8); }
  else if (h == Hour::Dawn) {
    backdrop(c, "#121a45", "#e8895a", 0, horizon); stars(c, t, 40, horizon * 0.42); glow(c, 760, horizon, 620, "#ffb46a", 0.75);
    for (int i = 0; i < 5; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 12, 1300) - 110, horizon - 380 + rnd(i + 3) * 300, 0.8 + rnd(i + 5), "rgba(94,60,104,.55)");
  } else {
    backdrop(c, "#4aa6e0", "#cdeefa", 0, horizon);
    for (int i = 0; i < 5; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 14, 1300) - 110, 240 + rnd(i + 3) * (horizon - 500), 0.8 + rnd(i + 5), "rgba(255,255,255,.85)");
  }
}
/** Sea from y0 down to y1 with rolling wave marks. */
inline void seaBand(Canvas& c, double t, double y0, double y1, Rgba top = "#2a8ca8", Rgba deep = "#134a6b") {
  auto g = c.createLinearGradient(0, y0, 0, y1); g.addColorStop(0, top).addColorStop(1, deep); c.fillStyle(g); c.fillRect(-200, y0, 1480, y1 - y0);
  line(c, {{-200, y0}, {1280, y0}}, LINE2D, 5, false);
  for (int i = 0; i < 46; i++) {
    const double k = rnd(i + 2), y = y0 + 20 + k * (y1 - y0 - 30), x = std::fmod(rnd(i) * 1400 + t * (14 + 44 * k), 1400) - 160, w = 14 + 40 * k;
    line(c, {{x - w, y}, {x - w * 0.35, y - 4 - 6 * k}, {x + w * 0.35, y + 1}, {x + w, y - 4 - 6 * k}}, "rgba(225,248,255,.34)", 3 + 3 * k);
  }
}
inline void capitolio(Canvas& c, double x, double base, double s, Rgba stone = "#efe6d2", Rgba ink = "#1b2033") {
  c.save(); c.translate(x, base); c.scale(s, s);
  c.beginPath(); c.rect(-230, -110, 460, 110); paint(c, bothInk(stone, ink, 5));
  for (int i = -7; i <= 7; i++) { c.fillStyle(rgba(ink, 0.5)); c.fillRect(i * 29 - 5, -88, 10, 64); }
  poly(c, {{-96, -110}, {0, -160}, {96, -110}}); paint(c, bothInk(stone, ink, 5));
  c.beginPath(); c.rect(-70, -220, 140, 70); paint(c, bothInk(stone, ink, 5));
  for (int i = -3; i <= 3; i++) { c.fillStyle(rgba(ink, 0.5)); c.fillRect(i * 19 - 4, -210, 8, 50); }
  curve(c, {{-64, -220, 1}, {-56, -288}, {0, -326}, {56, -288}, {64, -220, 1}}); paint(c, bothInk(stone, ink, 5));
  for (int i = -2; i <= 2; i++) line(c, {{i * 24.0, -220}, {i * 20.0, -282}, {0, -324}}, rgba(ink, 0.35), 3);
  c.beginPath(); c.rect(-14, -352, 28, 30); paint(c, bothInk(stone, ink, 5)); line(c, {{0, -352}, {0, -380}}, ink, 6, false);
  c.restore();
}
/** Row of old town houses standing on y = base. lit = share of windows with light (0..1). */
inline void oldTown(Canvas& c, double t, double base, Hour h, double lit = 0, int seed = 0, double tall = 1) {
  const char* day[] = {"#e98f6b", "#f2c45a", "#7fc2b4", "#e6a6b4", "#9cb7e0", "#d9d3b8"};
  double x = -60;
  for (int i = 0; x < 1140; i++) {
    const double w = 96 + 90 * rnd(i + seed), hh = (120 + 190 * rnd(i + seed + 31)) * tall;
    const Rgba col = h == Hour::Day ? Rgba(day[(i + seed) % 6]) : h == Hour::Dawn ? mixHex(Rgba(day[(i + seed) % 6]), "#2a2350", 0.72) : mixHex(Rgba(day[(i + seed) % 6]), "#0d1230", 0.84);
    c.beginPath(); c.rect(x, base - hh, w, hh); paint(c, bothInk(col, LINE2D, 5));
    c.beginPath(); c.rect(x - 6, base - hh - 16, w + 12, 18); paint(c, bothInk(mixHex(col, "#ffffff", h == Hour::Day ? 0.4 : 0.12), LINE2D, 4));
    for (double wy = base - hh + 24; wy < base - 74; wy += 62) for (double wx = x + 18; wx < x + w - 30; wx += 40) {
      const int id = int(wx * 7 + wy * 13) + seed; const bool on = rnd(id) < lit && std::fmod(rnd(id + 1) * 7 + t * 0.35, 7) > 0.3;
      c.beginPath(); c.roundRect(wx, wy, 22, 38, 9); paint(c, bothInk(on ? Rgba("#ffd879") : mixHex(col, "#101430", 0.55), LINE2D, 3));
    }
    for (double wx = x + 14; wx < x + w - 34; wx += 46) { c.beginPath(); c.moveTo(wx, base); c.lineTo(wx, base - 38); c.arc(wx + 17, base - 38, 17, PI, 2 * PI); c.lineTo(wx + 34, base); c.closePath(); paint(c, bothInk(mixHex(col, "#101430", 0.55), LINE2D, 3)); }
    x += w + 4;
  }
}
inline void palm(Canvas& c, double t, double x, double base, double s = 1, double phase = 0) {
  c.save(); c.translate(x, base); c.scale(s, s);
  const double sw = 10 * std::sin(t * 1.9 + phase);
  taper(c, {0, 0}, {-26, -190}, {22 + sw, -390}, 34, 26, 20, "#7c5436");
  for (int i = 1; i < 9; i++) { const double k = i / 9.; const double px = (1 - k) * (1 - k) * 0 + 2 * (1 - k) * k * -26 + k * k * (22 + sw), py = (1 - k) * (1 - k) * 0 + 2 * (1 - k) * k * -190 + k * k * -390; line(c, {{px - 13, py + 3}, {px + 13, py - 3}}, "rgba(27,32,51,.5)", 4, false); }
  const double ang[] = {-3.05, -2.45, -1.75, -1.15, -0.45, 0.15};
  for (int i = 0; i < 6; i++) {
    const double a = ang[i] + 0.05 * std::sin(t * 2.3 + phase + i), ex = 22 + sw + std::cos(a) * 200, ey = -390 + std::sin(a) * 150 + 70;
    const double mx = 22 + sw + std::cos(a) * 116, my = -390 + std::sin(a) * 120 - 34;
    curve(c, {{22 + sw, -396, 1}, {mx, my - 20}, {ex, ey, 1}, {mx, my + 30}}); paint(c, bothInk(i % 2 ? "#3f8f4e" : "#4fa85a", LINE2D, 5));
    line(c, {{22 + sw, -394}, {mx, my + 4}, {ex, ey}}, "rgba(27,32,51,.4)", 3);
  }
  ell(c, 12 + sw, -382, 17, 17, 0, bothInk("#8d6a3a", LINE2D, 5)); ell(c, 40 + sw, -378, 16, 16, 0, bothInk("#8d6a3a", LINE2D, 5));
  c.restore();
}
/** The Malecon: a low stone sea wall whose top is at y. */
inline void malecon(Canvas& c, double y, Rgba stone = "#c9b998") {
  c.beginPath(); c.rect(-200, y, 1480, 92); paint(c, bothInk(mixHex(stone, "#000000", 0.18), LINE2D, 6));
  c.beginPath(); c.rect(-200, y - 24, 1480, 34); paint(c, bothInk(stone, LINE2D, 6));
  for (int i = 0; i < 12; i++) line(c, {{i * 104.0 - 10, y + 12}, {i * 104.0 - 10, y + 90}}, "rgba(27,32,51,.4)", 4, false);
}
/** Pavement with a kerb; top at y. */
inline void street(Canvas& c, double y, Rgba col = "#b9a58a") {
  c.beginPath(); c.rect(-200, y, 1480, 2300 - y); paint(c, bothInk(col, LINE2D, 6));
  c.fillStyle(mixHex(col, "#000000", 0.25)); c.fillRect(-200, y + 250, 1480, 1400);
  line(c, {{-200, y + 250}, {1280, y + 250}}, LINE2D, 6, false);
  for (int i = -1; i < 8; i++) { line(c, {{i * 170.0 + 40, y}, {i * 210.0 - 80, y + 250}}, "rgba(27,32,51,.28)", 4, false); c.fillStyle("#d9cfb5"); c.fillRect(i * 230.0 + 30, y + 400, 130, 22); }
}
inline void harbourCrane(Canvas& c, double x, double base, double s, Rgba col) {
  c.save(); c.translate(x, base); c.scale(s, s);
  for (double dx : {-46.0, 46.0}) line(c, {{dx, 0}, {dx * 0.3, -330}}, col, 16, false);
  for (int i = 0; i < 6; i++) line(c, {{-40 + i * 4.0, -i * 54.0}, {40 - (i + 1) * 4.0, -(i + 1) * 54.0}}, col, 7, false);
  line(c, {{-190, -330}, {90, -330}}, col, 20, false); line(c, {{0, -400}, {-190, -330}}, col, 5, false); line(c, {{0, -400}, {90, -330}}, col, 5, false); line(c, {{0, -330}, {0, -400}}, col, 12, false);
  line(c, {{-150, -330}, {-150, -210}}, col, 4, false);
  c.restore();
}
/** Grey patrol ship, waterline at y. */
inline void patrolShip(Canvas& c, double t, double x, double y, double s = 1) {
  c.save(); c.translate(x, y + 2 * std::sin(t * 1.6)); c.scale(s, s);
  poly(c, {{-250, -46}, {230, -46}, {196, 12}, {-200, 12}}); paint(c, bothInk("#6d788c", LINE2D, 6));
  poly(c, {{-80, -46}, {-52, -108}, {70, -108}, {104, -46}}); paint(c, bothInk("#8b96a9", LINE2D, 6));
  line(c, {{6, -108}, {6, -190}}, LINE2D, 8, false); line(c, {{-26, -160}, {40, -160}}, LINE2D, 6, false);
  line(c, {{-120, -58}, {-196, -74}}, LINE2D, 12, false); c.beginPath(); c.rect(-144, -74, 44, 28); paint(c, bothInk("#8b96a9", LINE2D, 5));
  c.restore();
}
}  // namespace lib
