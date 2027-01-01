// prop.flat_objects: 2D 1950s car, tanker, oil barrel, fuel gauge, balance scale, rubber stamp, lectern with
// microphones, candle, document, magnifying glass, snapping rope and dove.
#pragma once
#include "flat_flags.h"

namespace lib {
/** Side view of a 1950s sedan, wheels standing on y = ground. About 520 px long at s = 1. */
inline void oldCar(Canvas& c, double t, double x, double ground, double s = 1, Rgba body = "#3fb3ac", double roll = 0) {
  c.save(); c.translate(x, ground + 2 * std::sin(t * 9) * (roll > 0 ? 1 : 0)); c.scale(s, s);
  ell(c, 0, 4, 290, 22, 0, fillInk("rgba(10,14,30,.3)"));
  curve(c, {{-128, -150, 1}, {-92, -226}, {10, -236}, {92, -222}, {142, -150, 1}}); paint(c, bothInk("#f1e6c8", LINE2D, 7));
  curve(c, {{-102, -156, 1}, {-78, -212}, {-6, -216, 1}, {-6, -156, 1}}); paint(c, bothInk("#a8d8ea", LINE2D, 6));
  curve(c, {{12, -156, 1}, {12, -216, 1}, {78, -206}, {112, -156, 1}}); paint(c, bothInk("#a8d8ea", LINE2D, 6));
  curve(c, {{-262, -62, 1}, {-264, -118}, {-228, -148}, {-140, -156}, {150, -154}, {236, -172}, {268, -128}, {262, -62, 1}}); paint(c, bothInk(body, LINE2D, 7));
  curve(c, {{-250, -110, 1}, {-80, -104}, {80, -110}, {258, -126, 1}, {260, -100, 1}, {60, -88}, {-100, -84}, {-258, -92, 1}}); paint(c, bothInk("#f1e6c8", LINE2D, 5));
  for (double bx : {-250.0, 240.0}) { c.beginPath(); c.roundRect(bx - 34, -76, 68, 24, 10); paint(c, bothInk("#dfe5ee", LINE2D, 5)); }
  ell(c, -246, -126, 14, 14, 0, bothInk("#fff3b0", LINE2D, 5)); ell(c, 256, -140, 8, 18, 0, bothInk("#d0262f", LINE2D, 4));
  for (double wx : {-158.0, 160.0}) {
    ell(c, wx, -50, 66, 66, 0, bothInk(body, LINE2D, 6)); ell(c, wx, -46, 50, 50, 0, fillInk("#222633")); ell(c, wx, -46, 34, 34, 0, fillInk("#f4f1e8")); ell(c, wx, -46, 20, 20, 0, bothInk("#c9d0da", LINE2D, 4));
    line(c, {{wx, -46}, {wx + 18 * std::cos(roll), -46 + 18 * std::sin(roll)}}, LINE2D, 5, false);
  }
  c.restore();
}
/** Side view of an oil tanker, waterline at y. About 640 px long at s = 1, bow to the left. */
inline void tanker(Canvas& c, double t, double x, double y, double s = 1) {
  c.save(); c.translate(x, y + 4 * std::sin(t * 1.7)); c.rotate(0.012 * std::sin(t * 1.3)); c.scale(s, s);
  poly(c, {{-340, -86}, {310, -86}, {300, 14}, {-268, 14}}); paint(c, bothInk("#2b3148", LINE2D, 7));
  c.fillStyle("#a33a30"); c.fillRect(-284, -14, 585, 26);
  for (int i = 0; i < 4; i++) { c.beginPath(); c.roundRect(-250 + i * 104, -118, 74, 32, 14); paint(c, bothInk("#c8cbd3", LINE2D, 5)); }
  c.beginPath(); c.rect(180, -196, 104, 110); paint(c, bothInk("#eef0f4", LINE2D, 6));
  for (int i = 0; i < 3; i++) { c.fillStyle("#31476e"); c.fillRect(190 + i * 30, -182, 20, 18); }
  c.beginPath(); c.rect(236, -244, 36, 48); paint(c, bothInk("#e0a03a", LINE2D, 6));
  c.restore();
}
inline void barrel(Canvas& c, double x, double ground, double s = 1, Rgba col = "#2f5d8f") {
  c.save(); c.translate(x, ground); c.scale(s, s);
  ell(c, 0, 4, 92, 16, 0, fillInk("rgba(10,14,30,.3)"));
  curve(c, {{-70, -180, 1}, {70, -180, 1}, {82, -90}, {70, 0, 1}, {-70, 0, 1}, {-82, -90}}); paint(c, bothInk(col, LINE2D, 7));
  ell(c, 0, -180, 70, 18, 0, bothInk(mixHex(col, "#ffffff", 0.25), LINE2D, 6));
  for (double yy : {-128.0, -54.0}) line(c, {{-78, yy}, {0, yy + 10}, {78, yy}}, LINE2D, 7);
  words(c, "OIL", 0, -88, 44, "#f4ead2", 7);
  c.restore();
}
/** Semicircle fuel gauge; v = 1 full, 0 empty. */
inline void gauge(Canvas& c, double x, double y, double r, double v) {
  c.beginPath(); c.arc(x, y, r, PI, 2 * PI); c.closePath(); paint(c, bothInk("#f4ead2", LINE2D, 9));
  c.lineWidth(r * 0.14);
  const double a[] = {1.04, 1.36, 1.68, 1.96}; const char* col[] = {"#d0262f", "#e8a33a", "#4f9a63"};
  for (int i = 0; i < 3; i++) { c.beginPath(); c.arc(x, y, r * 0.8, PI * a[i], PI * a[i + 1]); c.strokeStyle(col[i]); c.stroke(); }
  words(c, "E", x - r * 0.58, y - r * 0.14, r * 0.2, "#26231c"); words(c, "F", x + r * 0.58, y - r * 0.14, r * 0.2, "#26231c");
  const double q = PI * (1.07 + 0.86 * clamp(v));
  line(c, {{x, y}, {x + std::cos(q) * r * 0.76, y + std::sin(q) * r * 0.76}}, LINE2D, 14, false); ell(c, x, y, r * 0.09, r * 0.09, 0, fillInk(LINE2D));
}
/** Balance scale: pivot at (x, y), beam half-length arm, tilt > 0 lowers the right pan. draw(side, px, py) fills the pans. */
inline void balanceScale(Canvas& c, double x, double y, double arm, double ground, double tilt, const std::function<void(int, double, double)>& draw) {
  line(c, {{x, y}, {x, ground}}, LINE2D, 40, false); line(c, {{x, y}, {x, ground}}, "#c9a24c", 26, false);
  c.beginPath(); c.roundRect(x - 130, ground - 20, 260, 42, 18); paint(c, bothInk("#c9a24c", LINE2D, 7));
  for (int s : {-1, 1}) {
    const double ex = x + s * arm * std::cos(tilt), ey = y + s * arm * std::sin(tilt), py = ey + 230;
    line(c, {{ex, ey}, {ex - 130, py}}, LINE2D, 6, false); line(c, {{ex, ey}, {ex + 130, py}}, LINE2D, 6, false);
    draw(s, ex, py);
    curve(c, {{ex - 160, py, 1}, {ex + 160, py, 1}, {ex + 96, py + 44}, {ex - 96, py + 44}}); paint(c, bothInk("#c9a24c", LINE2D, 7));
  }
  line(c, {{x - arm * std::cos(tilt), y - arm * std::sin(tilt)}, {x + arm * std::cos(tilt), y + arm * std::sin(tilt)}}, LINE2D, 34, false);
  line(c, {{x - arm * std::cos(tilt), y - arm * std::sin(tilt)}, {x + arm * std::cos(tilt), y + arm * std::sin(tilt)}}, "#e0bd66", 20, false);
  ell(c, x, y, 30, 30, 0, bothInk("#f1d488", LINE2D, 7));
}
/** A rubber stamp print that slams in at time `hit`. */
inline void stamp2d(Canvas& c, double t, double hit, const std::string& s, double x, double y, double size, Rgba col = "#d0262f", double rot = -0.12) {
  if (t < hit) return;
  const double k = clamp((t - hit) / 0.12), sc = lerp(2.4, 1.0, k * k);
  c.save(); c.translate(x, y); c.rotate(rot); c.scale(sc, sc); c.globalAlpha(k);
  c.font("Anton-Regular", size); const double w = c.measureText(s) + size * 0.8, h = size * 1.4;
  c.beginPath(); c.roundRect(-w / 2, -h / 2, w, h, 18); c.fillStyle("rgba(255,250,240,.9)"); c.fill(); c.strokeStyle(col); c.lineWidth(size * 0.11); c.stroke();
  c.beginPath(); c.roundRect(-w / 2 + size * 0.14, -h / 2 + size * 0.14, w - size * 0.28, h - size * 0.28, 10); c.lineWidth(size * 0.035); c.stroke();
  words(c, s, 0, size * 0.04, size, col);
  c.restore();
}
/** Speaker's lectern with a plain star emblem (no real seal) and two microphones. top = y of the reading board. */
inline void lectern(Canvas& c, double x, double top, double w, Rgba wood = "#2a3760", bool emblem = true) {
  for (int s : {-1, 1}) { line(c, {{x + s * w * 0.16, top}, {x + s * w * 0.12, top - 60}, {x + s * w * 0.06, top - 96}}, LINE2D, 11); ell(c, x + s * w * 0.055, top - 104, 20, 28, s * -0.5, bothInk("#3c4152", LINE2D, 6)); }
  poly(c, {{x - w * 0.43, top + 30}, {x + w * 0.43, top + 30}, {x + w * 0.35, top + 900}, {x - w * 0.35, top + 900}}); paint(c, bothInk(wood, LINE2D, 8));
  c.beginPath(); c.roundRect(x - w / 2, top, w, 44, 12); paint(c, bothInk(mixHex(wood, "#ffffff", 0.2), LINE2D, 8));
  if (emblem) { ell(c, x, top + 190, w * 0.15, w * 0.15, 0, bothInk("#e3bd5c", LINE2D, 7)); ell(c, x, top + 190, w * 0.115, w * 0.115, 0, fillInk("#1d2a55")); star2d(c, x, top + 190, w * 0.09, "#f4ead2"); }
}
inline void candle(Canvas& c, double t, double x, double y, double s = 1) {
  c.save(); c.translate(x, y); c.scale(s, s);
  const double f = std::sin(t * 17) * 0.09 + std::sin(t * 29) * 0.06;
  glow(c, 0, -150, 420, "#ffb347", 0.42 + 0.08 * f);
  ell(c, 0, 4, 66, 16, 0, bothInk("#8a6a3c", LINE2D, 5));
  c.beginPath(); c.roundRect(-24, -110, 48, 112, 10); paint(c, bothInk("#f1e9d2", LINE2D, 6));
  line(c, {{0, -110}, {2, -128}}, LINE2D, 5, false);
  curve(c, {{0, -122}, {26, -150}, {10 + 30 * f, -180}, {4 + 44 * f, -212 - 40 * f, 1}, {-16, -172}, {-24, -146}}); paint(c, bothInk("#ffb02e", "#a5481c", 5));
  curve(c, {{0, -128}, {12, -146}, {2 + 20 * f, -178 - 20 * f, 1}, {-11, -150}}); paint(c, fillInk("#fff1a8"));
  c.restore();
}
/** A sheet of paper centred on (x, y) with a heading and grey text lines. */
inline void document2d(Canvas& c, double x, double y, double w, double h, const std::string& head, double rot = 0) {
  c.save(); c.translate(x, y); c.rotate(rot);
  c.fillStyle("rgba(0,10,25,.35)"); c.fillRect(-w / 2 + 14, -h / 2 + 18, w, h);
  c.beginPath(); c.rect(-w / 2, -h / 2, w, h); paint(c, bothInk("#f7f3e6", LINE2D, 7));
  words(c, head, 0, -h / 2 + 70, 58, "#26231c", 0, "#000", "BarlowCondensed-ExtraBold");
  line(c, {{-w * 0.4, -h / 2 + 118}, {w * 0.4, -h / 2 + 118}}, "#26231c", 6, false);
  for (int i = 0; -h / 2 + 165 + i * 44 < h / 2 - 40; i++) line(c, {{-w * 0.4, -h / 2 + 165 + i * 44}, {w * (0.4 - 0.22 * rnd(i + 2)), -h / 2 + 165 + i * 44}}, "#b9b3a2", 14, false);
  c.restore();
}
inline void magnifier(Canvas& c, double x, double y, double r) {
  line(c, {{x + r * 0.72, y + r * 0.72}, {x + r * 1.9, y + r * 1.9}}, LINE2D, 58, false); line(c, {{x + r * 0.78, y + r * 0.78}, {x + r * 1.86, y + r * 1.86}}, "#7a4e33", 34, false);
  ell(c, x, y, r, r, 0, bothInk("rgba(170,220,255,.22)", LINE2D, 34)); c.beginPath(); c.arc(x, y, r, 0, 2 * PI); c.strokeStyle("#c9d0da"); c.lineWidth(18); c.stroke();
  line(c, {{x - r * 0.62, y - r * 0.2}, {x - r * 0.45, y - r * 0.5}, {x - r * 0.18, y - r * 0.64}}, "rgba(255,255,255,.8)", 12);
}
/** A thick rope from a to b that sags; after `snap` seconds it parts in the middle and both ends fall. */
inline void rope(Canvas& c, double t, double snap, vec2 a, vec2 b) {
  const vec2 m{(a.x + b.x) / 2, (a.y + b.y) / 2 + 70}; const double age = t - snap;
  auto strand = [&](const Pts& p) { curve(c, p, false); paint(c, strokeInk(LINE2D, 38)); curve(c, p, false); paint(c, strokeInk("#d7a75b", 24)); c.setLineDash({10, 22}); curve(c, p, false); paint(c, strokeInk("#8d6630", 24)); c.setLineDash({}); };
  if (age < 0) { const double q = 5 * std::sin(t * 3) + (age > -0.5 ? 8 * std::sin(t * 60) : 0); strand({{a.x, a.y}, {m.x, m.y + q}, {b.x, b.y}}); return; }
  const double fall = 1 - std::exp(-age * 4) * std::cos(age * 9);
  for (int i = 0; i < 2; i++) {
    const vec2 e = i ? b : a; const double dir = i ? -1 : 1;
    const vec2 tip{lerp(m.x - dir * 14, e.x + dir * 90, fall), lerp(m.y, e.y + 240, fall)};
    strand({{e.x, e.y}, {lerp((e.x + tip.x) / 2, e.x + dir * 60, fall), (e.y + tip.y) / 2 + 30}, {tip.x, tip.y}});
    for (int k = -1; k <= 1; k++) line(c, {{tip.x, tip.y}, {tip.x + dir * 14 * (1 - fall) + k * 18, tip.y + 34}}, "#d7a75b", 8, false);
  }
  if (age < 0.4) { const double k = age / 0.4; for (int i = 0; i < 10; i++) { const double q = i * PI / 5; line(c, {{m.x + std::cos(q) * (30 + 120 * k), m.y + std::sin(q) * (30 + 120 * k)}, {m.x + std::cos(q) * (70 + 190 * k), m.y + std::sin(q) * (70 + 190 * k)}}, Rgba(1, 0.96f, 0.75f, (float)(1 - k)), 14, false); } }
}
inline void dove(Canvas& c, double t, double x, double y, double s = 1) {
  c.save(); c.translate(x, y); c.scale(s, s); const double f = std::sin(t * 9);
  curve(c, {{4, -6}, {34, -50 - 58 * f}, {66, -44 - 40 * f}, {34, 2}}); paint(c, bothInk("#dfe6f2", LINE2D, 5));
  curve(c, {{-70, -14}, {-40, -24}, {10, -10}, {52, 6}, {92, -6, 1}, {84, 24, 1}, {36, 26}, {-22, 20}, {-54, 2}}); paint(c, bothInk("#ffffff", LINE2D, 5));
  poly(c, {{-68, -14}, {-90, -6}, {-64, -2}}); paint(c, bothInk("#e8a33a", LINE2D, 4)); ell(c, -50, -10, 4, 4, 0, fillInk(LINE2D));
  curve(c, {{-14, -6}, {2, -62 - 62 * f}, {40, -66 - 44 * f}, {22, 6}}); paint(c, bothInk("#ffffff", LINE2D, 5));
  line(c, {{-88, -4}, {-110, 14}}, "#4f7d3f", 6, false); for (int i = 0; i < 3; i++) ell(c, -96 - i * 8, 4 + i * 7 + (i % 2 ? -8 : 6), 10, 5, 0.7, fillInk("#6da24f"));
  c.restore();
}
}  // namespace lib
