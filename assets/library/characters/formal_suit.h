// wardrobe.formal_suit: dark suit, white shirt and tie for any Cast. Used by the leaders; give it other colours for other people.
#pragma once
#include "kit.h"
#include "kit/people_int.h"

namespace lib {
using namespace rk;
using namespace rk::people;
struct SuitOpt { std::string cloth = "#22304f", dark = "#141d33", light = "#3d5180", tie = "#c4262e", tieDark = "#8d1720"; double tieLength = 0.8, tieWidth = 13; std::string pin = ""; bool closed = true; };   // tieLength: share of the torso. pin: colour of a small lapel pin, empty = none
inline std::function<void(Canvas&, const Body&, double)> formalSuit(SuitOpt o = {}) {
  return [o](Canvas& c, const Body& b, double yaw) {
    const Rgba ink(INK), dark(o.dark), light(o.light), cloth(o.cloth), tie(o.tie), tieDark(o.tieDark); const double h = b.h, x = clamp(yaw, -1.1, 1.1) * 46, low = h * 0.56;
    weave(c, b, dark, light, 31, 0.8); c.fillStyle(Rgba(o.dark)); c.fillRect(-160, h * 0.93, 320, 120);
    piece(c, [&] { poly(c, {{x - 32, -20}, {x + 32, -20}, {x + 4, low}, {x - 4, low}}); }, Rgba("#f7f5ef"), ink, 1.1, 1.4);
    penStroke(c, {{x, low}, {x + 2, h * 0.78}, {x - 3, h}}, dark, 3.4, 0.6);
    { const double w = o.tieWidth, end = h * o.tieLength; auto t = [&] { poly(c, {{x - w * 0.42, 26}, {x + w * 0.42, 26}, {x + w, end - 16}, {x, end}, {x - w, end - 16}}); }; piece(c, t, tie, ink, 1.1, 2); t(); clipped(c, [&] { for (int i = 0; i < 9; i++) line(c, {{x - 30, 40.0 + i * 22}, {x + 30, 22.0 + i * 22}}, rgba(tieDark, 0.55), 3.5, false); }); piece(c, [&] { poly(c, {{x - 10, 10}, {x + 10, 10}, {x + 6, 29}, {x - 6, 29}}); }, tie, ink, 1.1, 1.8); }
    if (o.closed) button(c, x + 4, h * 0.67, 4.6, dark);
    for (int s : {-1, 1}) {
      piece(c, [&] { poly(c, {{x + s * 3, 12}, {x + s * 26, -18}, {x + s * 36, -8}, {x + s * 17, 28}}); }, Rgba("#fdfcf8"), ink, 1.1, 1.8);                                 // shirt collar
      piece(c, [&] { poly(c, {{x + s * 30, -20}, {x + s * 50, -14}, {x + s * 47, 34}, {x + s * 32, 41}, {x + s * 38, 54}, {x + s * 5, low + 2}}); }, cloth, ink, 1.3, 2.6); penStroke(c, {{x + s * 44, -4}, {x + s * 41, 28}}, rgba(light, 0.8), 1.8, 0.2);
      piece(c, [&] { c.beginPath(); c.roundRect(x * 0.8 + s * 40 - 17, h * 0.74, 34, 9, 2); }, dark, ink, 0.7, 1.2);
    }
    { const double q = x * 0.85 + 45; poly(c, {{q - 12, h * 0.36}, {q + 12, h * 0.335}, {q + 11, h * 0.38}, {q - 12, h * 0.405}}); paint(c, bothInk(Rgba("#fdfcf8"), ink, 1.6)); }
    if (!o.pin.empty()) ell(c, x * 0.95 - 40, 18, 5.4, 5.4, 0, bothInk(Rgba(o.pin), ink, 2.2));
  };
}
}  // namespace lib
