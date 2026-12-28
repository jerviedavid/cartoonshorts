// character.officer_dot: Officer Dot, town police. Auburn bob, navy uniform, peaked cap with a gold badge. Unimpressed by everything.
#pragma once
#include "kit.h"
#include "kit/people_int.h"

namespace lib {
using namespace rk;
using namespace rk::people;

inline void peakedCap(Canvas& c, double yaw, double) {
  const Rgba ink(INK), navy("#27406f"), dark("#172747"), gold("#f0c33c");
  at(c, {.x = yaw * 10, .y = 0}, [&] {
    auto top = [&] { curve(c, {{-92, -78, 1}, {-122, -112}, {-104, -138}, {-40, -154}, {40, -154}, {104, -138}, {122, -112}, {92, -78, 1}, {0, -66}}); };
    top(); paint(c, bothInk(ink, ink, 9)); top(); paint(c, fillInk(navy));
    top(); clipped(c, [&] { ell(c, -40, -142, 66, 15, -6, fillInk(Rgba("#3f5f9c"))); });
    auto band = [&] { curve(c, {{-98, -56, 1}, {0, -42}, {98, -56, 1}, {94, -86, 1}, {0, -72}, {-94, -86, 1}}); };
    band(); paint(c, bothInk(ink, ink, 7)); band(); paint(c, fillInk(dark));
    auto peak = [&] { curve(c, {{-80, -55, 1}, {0, -44}, {80, -55, 1}, {66, -36}, {0, -25}, {-66, -36}}); };
    peak(); paint(c, bothInk(Rgba("#101a30"), ink, 6)); penStroke(c, {{-50, -42}, {0, -34}, {30, -36}}, Rgba("#5d74a6"), 4, 0.2);
    const double x = yaw * 26; poly(c, {{x - 15, -112}, {x, -118}, {x + 15, -112}, {x + 12, -92}, {x, -83}, {x - 12, -92}}); paint(c, bothInk(gold, ink, 5)); ell(c, x, -101, 5, 5, 0, fillInk(Rgba("#b9831c")));
  });
}
inline void uniform(Canvas& c, const Body& b, double yaw) {
  const Rgba ink(INK), seam("#142344"), gold("#f0c33c"), light("#4a6aa8"); const double h = b.h, x = clamp(yaw, -1.1, 1.1) * 46;
  weave(c, b, seam, light, 11); c.fillStyle(Rgba("#1b2338")); c.fillRect(-150, h * 0.86, 300, 100);
  penStroke(c, {{x, 30}, {x + 1, h * 0.75}}, seam, 3.2, 0.7); for (int i = 0; i < 4; i++) button(c, x + 1, h * (0.27 + i * 0.13), 4, gold);
  for (int s : {-1, 1}) {
    piece(c, [&] { c.beginPath(); c.roundRect(x * 0.85 + s * 31 - 15, h * 0.32, 30, 32, 4); }, Rgba("#30497a"), seam, 1, 2); penStroke(c, {{x * 0.85 + s * 31 - 15, h * 0.37}, {x * 0.85 + s * 31, h * 0.4}, {x * 0.85 + s * 31 + 15, h * 0.37}}, seam, 2.2);
    piece(c, [&] { curve(c, {{x, 22, 1}, {x + s * 32, -18, 1}, {x + s * 42, 10, 1}, {x + s * 18, 40, 1}}); }, Rgba("#3b5a96"), ink, 1.2, 2.4);
  }
  { const double q = x * 0.85 + 32; poly(c, {{q - 11, h * 0.215}, {q, h * 0.19}, {q + 11, h * 0.215}, {q + 8, h * 0.29}, {q, h * 0.32}, {q - 8, h * 0.29}}); paint(c, bothInk(gold, ink, 3)); }
  piece(c, [&] { poly(c, {{x - 7, 24}, {x + 7, 24}, {x + 9, 78}, {x, 90}, {x - 9, 78}}); }, Rgba("#121a2e"), ink, 1, 1.6);
  c.fillStyle(Rgba("#241c1c")); c.fillRect(-150, h * 0.76, 300, h * 0.1); penStroke(c, {{-90, h * 0.76}, {90, h * 0.76}}, ink, 3); piece(c, [&] { c.beginPath(); c.roundRect(x * 0.8 - 14, h * 0.75, 28, h * 0.115, 3); }, gold, ink, 1.2, 1.8);
}
inline Cast officerDot() {
  Cast c; c.name = "officer_dot"; c.body = {.wt = 56, .wm = 64, .wb = 68, .h = 192, .col = "#2f4a80"}; c.hair = castOf("ivy").hair;
  c.hair.col = "#8a3f28"; c.hair.dark = "#4e2016"; c.hair.hi = "#b5603c"; c.legs = 246; c.cut = {{{2.0, 10}, {1.8, -22}, {1.4, 30}, {1.5, 8}, {0.9, -10}}}; c.browTop = -20; c.eyeY = 5; c.mouthY = 3; c.outfit = uniform; c.extra = peakedCap; return c;
}
inline const bool officerDotAdded = addCast(officerDot());
}  // namespace lib
