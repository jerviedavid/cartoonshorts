// prop.flat_military: 2D F-35 style jet (side view), fixed-wing drone (top view), missile and cartoon blast.
#pragma once
#include "flat_flags.h"

namespace lib {
/** Side view, nose to the left, about 380 px long at s = 1, centred on (x, y). */
inline void jet2d(Canvas& c, double t, double x, double y, double s = 1, double rot = 0, Rgba body = "#8d97a8") {
  c.save(); c.translate(x, y); c.rotate(rot); c.scale(s, s);
  const double f = 1 + 0.25 * std::sin(t * 41);
  curve(c, {{168, -6, 1}, {232 * f, 2}, {168, 12, 1}}); paint(c, fillInk("rgba(255,170,60,.9)"));
  curve(c, {{168, -2, 1}, {198 * f, 3}, {168, 9, 1}}); paint(c, fillInk("#fff2b8"));
  poly(c, {{70, -12}, {150, -92}, {180, -92}, {170, -8}}); paint(c, bothInk(mixHex(body, "#000000", 0.3), LINE2D, 6));                  // far tail fin
  curve(c, {{-192, 8, 1}, {-130, -14}, {-70, -30}, {10, -30}, {80, -20}, {172, -10, 1}, {174, 16, 1}, {80, 26}, {-60, 28}, {-140, 20}}); paint(c, bothInk(body, LINE2D, 6));
  curve(c, {{-130, -14}, {-92, -44}, {-48, -46}, {-12, -30}}); paint(c, bothInk("#2d3a55", LINE2D, 5));                                // canopy
  line(c, {{-92, -36}, {-66, -41}, {-44, -38}}, "rgba(190,225,255,.9)", 5);
  poly(c, {{90, -10}, {126, -86}, {160, -86}, {150, -6}}); paint(c, bothInk(mixHex(body, "#ffffff", 0.12), LINE2D, 6));             // near tail fin
  poly(c, {{-36, 12}, {70, 58}, {104, 58}, {84, 14}}); paint(c, bothInk(mixHex(body, "#000000", 0.16), LINE2D, 6));                   // wing
  poly(c, {{120, 14}, {186, 40}, {204, 40}, {170, 12}}); paint(c, bothInk(mixHex(body, "#000000", 0.22), LINE2D, 5));
  line(c, {{-60, 6}, {20, 2}, {120, 4}}, "rgba(27,32,51,.35)", 4);
  c.restore();
}
/** Top view, nose up at rot = 0, about 260 px span at s = 1. */
inline void drone2d(Canvas& c, double t, double x, double y, double s = 1, double rot = 0, Rgba body = "#c9ced8") {
  c.save(); c.translate(x, y); c.rotate(rot); c.scale(s, s);
  poly(c, {{-132, -6}, {-128, -20}, {-14, -30}, {14, -30}, {128, -20}, {132, -6}, {12, -2}, {-12, -2}}); paint(c, bothInk(body, LINE2D, 7));
  curve(c, {{0, -96}, {16, -66}, {15, 20}, {8, 74}, {-8, 74}, {-15, 20}, {-16, -66}}); paint(c, bothInk(body, LINE2D, 7));
  poly(c, {{-6, 56}, {-48, 88}, {-42, 100}, {0, 78}, {42, 100}, {48, 88}, {6, 56}}); paint(c, bothInk(mixHex(body, "#000000", 0.18), LINE2D, 6));
  ell(c, 0, -60, 7, 14, 0, fillInk("#2d3a55"));
  ell(c, 0, 80, 26 * std::fabs(std::cos(t * 37)) + 3, 5, 0, fillInk("rgba(240,245,255,.75)"));
  c.restore();
}
/** Missile pointing up at rot = 0, about 260 px tall at s = 1. */
inline void missile2d(Canvas& c, double x, double y, double s = 1, double rot = 0) {
  c.save(); c.translate(x, y); c.rotate(rot); c.scale(s, s);
  poly(c, {{-24, 60}, {-56, 128}, {-24, 116}}); paint(c, bothInk("#c8372c", LINE2D, 6));
  poly(c, {{24, 60}, {56, 128}, {24, 116}}); paint(c, bothInk("#c8372c", LINE2D, 6));
  curve(c, {{0, -132, 1}, {20, -100}, {26, -60, 1}, {26, 116, 1}, {-26, 116, 1}, {-26, -60, 1}, {-20, -100}}); paint(c, bothInk("#e6e8ee", LINE2D, 6));
  c.fillStyle("#c8372c"); c.fillRect(-23, -54, 46, 16); c.fillRect(-23, 82, 46, 10);
  c.restore();
}
/** Cartoon explosion: flash, fireball, shock ring and flying debris. age = seconds since the hit. */
inline void blast2d(Canvas& c, double x, double y, double age, double s = 1, int seed = 0) {
  if (age <= 0) return;
  const double grow = 1 - std::exp(-age * 9), fade = clamp(1 - (age - 0.45) / 1.1);
  glow(c, x, y, 520 * s * (0.4 + grow), "#ffb347", 0.75 * std::exp(-age * 1.6));
  if (age < 0.5) { c.beginPath(); c.ellipse(x, y, 420 * s * age / 0.5 + 40, 150 * s * age / 0.5 + 14, 0, 0, PI * 2); c.strokeStyle(Rgba(1, 0.95f, 0.8f, (float)(1 - age / 0.5))); c.lineWidth(16 * (1 - age / 0.5) + 2); c.stroke(); }
  if (fade > 0) {
    c.save(); c.globalAlpha(fade);
    const Rgba col[] = {Rgba("#d9482b"), Rgba("#f28b30"), Rgba("#ffd257"), Rgba("#fff5c9")};
    for (int k = 0; k < 4; k++) {
      Pts p; const double r = s * (175 - k * 40) * grow;
      for (int i = 0; i < 22; i++) { const double a = i / 22. * PI * 2, q = r * (i % 2 ? 0.78 : 1.08 + 0.22 * rnd(i + seed + k)) * (1 + 0.04 * std::sin(age * 30 + i)); p.push_back({x + std::cos(a) * q, y + std::sin(a) * q * 0.86 - 20 * s * k * 0.4}); }
      curve(c, p); paint(c, k ? fillInk(col[k]) : bothInk(col[0], LINE2D, 7));
    }
    c.restore();
  }
  for (int i = 0; i < 16; i++) {
    const double a = -PI * (0.08 + 0.84 * rnd(i + seed + 20)), v = s * (380 + 520 * rnd(i + seed + 40)), px = x + std::cos(a) * v * age, py = y + std::sin(a) * v * age + 620 * age * age;
    if (py < y + 60 && age < 1.4) { c.save(); c.translate(px, py); c.rotate(age * 9 + i); poly(c, {{-10, -6}, {12, -2}, {-2, 10}}); paint(c, bothInk("#3a3448", LINE2D, 3)); c.restore(); }
  }
}
}  // namespace lib
