// character.gus_night: Gus asleep on his feet. The same man as `gus` (head, moustache, proportions are copied from him), in striped pyjamas and a nightcap.
// character.mystery_figure: his plain dark outline, for scenes that must not say yet who it is.
#pragma once
#include "kit.h"
#include "kit/people_int.h"

namespace lib {
using namespace rk;
using namespace rk::people;

/** A soft nightcap that flops to the picture's right. flat: one colour, no details. */
inline void nightcap(Canvas& c, double yaw, Rgba cap, Rgba band, Rgba ink, bool flat) {
  at(c, {.x = yaw * 9, .y = 0}, [&] {
    auto cone = [&] { curve(c, {{-91, -62, 1}, {-86, -100}, {-52, -136}, {4, -150}, {64, -138}, {104, -100}, {124, -52}, {128, -14, 1}, {108, -26}, {96, -56, 1}}); };
    cone(); paint(c, bothInk(ink, ink, 9)); cone(); paint(c, fillInk(cap));
    if (!flat) {
      cone(); clipped(c, [&] { for (int i = 0; i < 5; i++) line(c, {{-70.0 + i * 44, -40}, {-46.0 + i * 38, -100}, {10.0 + i * 30, -160}}, Rgba("#f3ead6"), 9); });
      penStroke(c, {{60, -112}, {86, -92}, {98, -62}}, ink, 4, 0.2);
    }
    auto rim = [&] { curve(c, {{-99, -52, 1}, {-60, -42}, {0, -37}, {60, -42}, {99, -52, 1}, {95, -82, 1}, {50, -70}, {0, -66}, {-50, -70}, {-95, -82, 1}}); };
    rim(); paint(c, bothInk(ink, ink, 8)); rim(); paint(c, fillInk(band));
    ell(c, 128, -4, 19, 19, 0, bothInk(band, ink, 7));
    if (!flat) { penStroke(c, {{120, -10}, {128, -2}, {136, -10}}, Rgba("#c9bfa6"), 2.6); penStroke(c, {{120, 4}, {130, 8}}, Rgba("#c9bfa6"), 2.6); }
  });
}
inline void pyjamas(Canvas& c, const Body& b, double yaw) {
  const Rgba blue("#5b7fb8"), ink(INK); const double h = b.h, x = clamp(yaw, -1.1, 1.1) * 46;
  for (int i = -8; i < 9; i++) { double u = i * 17 + x * 0.6; line(c, {{u * 0.84, -10}, {u, h + 6}}, blue, 6.5); }
  penStroke(c, {{x, 28}, {x + 1, h * 0.6}, {x, h}}, ink, 2.8, 0.6);
  for (int i = 0; i < 4; i++) button(c, x + 8, h * (0.3 + i * 0.18), 4.2, Rgba("#f6efdc"));
  for (int s : {-1, 1}) piece(c, [&] { curve(c, {{x, 20, 1}, {x + s * 34, -18, 1}, {x + s * 44, 8, 1}, {x + s * 20, 42, 1}}); }, Rgba("#f6efdc"), ink, 1.2, 2.4);
  piece(c, [&] { c.beginPath(); c.roundRect(x * 0.8 + 26, h * 0.36, 26, 28, 4); }, Rgba("#dfe7f2"), ink, 1, 1.8);
}
inline Cast gusNight() {
  Cast c = castOf("gus"); auto own = c.extra; c.name = "gus_night"; c.body.col = "#dfe7f2"; c.browTop = -30; c.outfit = pyjamas;
  c.extra = [own](Canvas& k, double y, double p) { own(k, y, p); nightcap(k, y, Rgba("#c0453c"), Rgba("#f3ead6"), Rgba(INK), false); };
  return c;
}
inline Cast mysteryFigure() {
  Cast c = castOf("gus"); c.name = "mystery_figure"; c.body.col = "#14141f"; const Rgba dark("#14141f");
  c.outfit = [dark](Canvas& k, const Body&, double) { k.fillStyle(dark); k.fillRect(-200, -60, 400, 420); };
  c.extra = [dark](Canvas& k, double y, double) { ell(k, 0, 0, 101, 101, 0, fillInk(dark)); nightcap(k, y, dark, dark, dark, true); };
  return c;
}
inline const bool gusNightAdded = addCast(gusNight()), mysteryAdded = addCast(mysteryFigure());
}  // namespace lib
