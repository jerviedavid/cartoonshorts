// character.trump_2026: documentary caricature of Donald Trump. Actor name "trump_2026".
// Swept blond hair, narrow eyes, small pursed mouth, square jaw; navy suit, white shirt, long red tie. Every face and pose of the engine works.
#pragma once
#include "formal_suit.h"

namespace lib {
inline Hair trumpHair() {
  Hair h; h.on = true; h.col = "#ecbc55"; h.dark = "#b17a2a"; h.hi = "#fbe2a0"; h.volume = 6; h.top = 4;
  h.line = {{-175, 66}, {-140, 62}, {-112, 50}, {-94, 34}, {-82, 20}, {-74, -6}, {-66, -34}, {-50, -48}, {-20, -52}, {14, -53}, {44, -50}, {62, -38}, {72, -8}, {82, 20}, {94, 34}, {112, 50}, {140, 62}, {175, 66}};
  // one long wave: starts low on the picture's left, rolls forward over the forehead and ends in a soft wing on the right
  Lock q; q.sway = 0.7; q.p = {{-96, -30, 40, 1, 20}, {-108, -66, 40, 0, 0}, {-90, -106, 40, 0, 4}, {-46, -132, 38, 0, 16}, {12, -138, 26, 0, 30}, {66, -124, 8, 0, 44}, {104, -88, -8, 0, 40}, {114, -48, -12, 1, 30}, {94, -44, 18, 0, 50}, {74, -36, 52, 1, 66}, {38, -52, 80, 0, 84}, {-6, -46, 94, 0, 94}, {-50, -34, 86, 0, 74}, {-76, -26, 66, 1, 50}};
  q.shine = {{-82, -84, 44, 0, 8}, {-40, -116, 44, 0, 20}, {20, -122, 32, 0, 36}, {60, -108, 16, 0, 44}, {16, -106, 48, 0, 50}, {-40, -96, 58, 0, 36}};
  q.strands = {{{-84, -38, 60, 0, 36}, {-64, -86, 60, 0, 34}, {10, -106, 48, 0, 50}}, {{-54, -42, 82, 0, 66}, {-14, -80, 74, 0, 66}, {66, -88, 26, 0, 56}}, {{-8, -52, 94, 0, 92}, {34, -72, 78, 0, 78}, {92, -66, 6, 0, 46}}}; h.locks.push_back(q);
  h.strands = {{{-84, -20, 0}, {-94, 6, 0}, {-104, 30, 0}}, {{84, -20, 0}, {94, 6, 0}, {104, 30, 0}}, {{-108, -40, 0}, {-118, 0, 0}, {-126, 36, 0}}, {{108, -40, 0}, {118, 0, 0}, {126, 36, 0}}}; return h;
}
inline Cast trump2026() {
  Cast c; c.name = "trump_2026"; c.body = {.wt = 66, .wm = 76, .wb = 74, .h = 206, .cr = 0.66, .ch = 0.14, .col = "#22345c"}; c.hair = trumpHair(); c.legs = 246; c.h = 1.04;
  c.eyeX = 29; c.eyeY = 3; c.eyeS = 0.9; c.browY = 3; c.mouthY = 7; c.browTop = -24; c.cut = {{{2.4, 84}, {1.6, 30}, {2.7, 45}, {1.0, 0}, {0.6, 10}}};
  c.outfit = formalSuit({.cloth = "#22345c", .dark = "#131f3d", .light = "#40588f", .tie = "#d0232c", .tieDark = "#8f141c", .tieLength = 0.97, .tieWidth = 15, .pin = "#c8372c", .closed = false});
  c.extra = [](Canvas& k, double y, double p) {
    const Rgba crease("rgba(150,96,70,.62)"); for (int s : {-1, 1}) { vec3 a = onHead(s * 17.0, 31, y, p), b = onHead(s * 33.0, 45, y, p), e = onHead(s * 35.0, 62, y, p); if (b.z > 50 && e.z > 34) penStroke(k, {{a.x, a.y}, {b.x, b.y}, {e.x, e.y}}, crease, 3.2, 0.2); vec3 u = onHead(s * 17.0, 28, y, p), v = onHead(s * 30.0, 33, y, p), w = onHead(s * 43.0, 27, y, p); if (w.z > 40 && u.z > 40) penStroke(k, {{u.x, u.y}, {v.x, v.y}, {w.x, w.y}}, rgba(crease, 0.5), 2.4, 0.2); }
    vec3 n0 = onHead(-4, 24, y, p), n1 = onHead(-9, 38, y, p), n2 = onHead(5, 41, y, p); if (std::fabs(y) < 1.15) penStroke(k, {{n0.x, n0.y}, {n1.x, n1.y}, {n2.x, n2.y}}, Rgba("rgba(110,66,52,.85)"), 3.6, 0.25);
    vec3 j0 = onHead(-24, 86, y, p, 104), j1 = onHead(0, 92, y, p, 104), j2 = onHead(24, 86, y, p, 104); if (std::fabs(y) < 0.5) penStroke(k, {{j0.x, j0.y}, {j1.x, j1.y}, {j2.x, j2.y}}, crease, 2.8, 0.2); };
  return c;
}
inline const bool trumpAdded = addCast(trump2026());
}  // namespace lib
