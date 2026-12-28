// character.doctor_fern: Doctor Fern. Silver curls, round glasses, white coat over a green jumper, stethoscope.
#pragma once
#include "kit.h"
#include "kit/people_int.h"

namespace lib {
using namespace rk;
using namespace rk::people;

inline void doctorCoat(Canvas& c, const Body& b, double yaw) {
  const Rgba ink(INK), seam("#9fa8bd"), green("#3f8f6b"); const double h = b.h, x = clamp(yaw, -1.1, 1.1) * 46;
  weave(c, b, seam, Rgba("#ffffff"), 21, 0.6);
  piece(c, [&] { poly(c, {{x - 30, -20}, {x + 30, -20}, {x + 3, h * 0.44}, {x - 3, h * 0.44}}); }, green, ink, 1.1, 1.6); penStroke(c, {{x - 20, 8}, {x, 20}, {x + 20, 8}}, Rgba("#28604a"), 4);
  penStroke(c, {{x, h * 0.44}, {x + 2, h * 0.7}, {x, h}}, ink, 3, 0.7); for (int i = 0; i < 3; i++) button(c, x + 9, h * (0.52 + i * 0.13), 4.2, Rgba("#c9d0de"));
  for (int s : {-1, 1}) {
    piece(c, [&] { poly(c, {{x + s * 28, -20}, {x + s * 46, -14}, {x + s * 40, 40}, {x + s * 26, 44}, {x + s * 30, 56}, {x + s * 3, h * 0.45}}); }, Rgba("#fbfaf6"), ink, 1.2, 2.4);
    piece(c, [&] { c.beginPath(); c.roundRect(x * 0.8 + s * 36 - 16, h * 0.66, 32, 34, 4); }, Rgba("#e6e9f1"), Rgba("#6f7890"), 1, 1.8);
  }
  line(c, {{x - 32, -10}, {x - 30, 40}, {x - 12, 74}, {x + 8, 84}}, ink, 7.5); line(c, {{x + 32, -10}, {x + 30, 44}, {x + 10, 82}}, ink, 7.5); line(c, {{x + 8, 84}, {x + 8, 104}}, ink, 7.5); ell(c, x + 8, 112, 11, 11, 0, bothInk(Rgba("#c9d3de"), ink, 4));
}
inline Cast doctorFern() {
  Cast c; c.name = "doctor_fern"; c.body = {.wt = 52, .wm = 62, .wb = 72, .h = 224, .cr = 0.8, .ch = 0.08, .col = "#f2f1ec"}; c.hair = castOf("leo").hair;
  c.hair.col = "#c3c4cf"; c.hair.dark = "#83859a"; c.hair.hi = "#eceef4"; c.brow = "#6f6c7c"; c.glasses.on = true; c.glasses.col = "#8a3440"; c.eyeX = 33; c.eyeY = 4; c.eyeS = 1.08; c.browY = -10; c.mouthY = 7; c.legs = 214; c.cut = {{{1.7, -8}, {2.1, 24}, {1.4, -18}, {1.6, 10}, {0.8, 6}}}; c.outfit = doctorCoat; return c;
}
inline const bool doctorFernAdded = addCast(doctorFern());
}  // namespace lib
