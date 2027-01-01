// character.xi_jinping_2026: documentary caricature of Xi Jinping. Actor name "xi_jinping_2026".
// Black hair with a neat side parting, broad calm face with full cheeks, level brows; slate suit, white shirt, dark red tie. Every face and pose of the engine works.
#pragma once
#include "formal_suit.h"

namespace lib {
inline Hair xiHair() {
  Hair h; h.on = true; h.col = "#26242e"; h.dark = "#121118"; h.hi = "#55536a"; h.volume = 6; h.top = 5;
  h.line = {{-175, 52}, {-138, 48}, {-108, 34}, {-92, 16, 1}, {-80, 14, 1}, {-74, -14}, {-64, -40}, {-46, -56}, {-34, -66, 1}, {-10, -60}, {22, -58}, {50, -50}, {66, -34}, {75, -10}, {80, 14, 1}, {92, 16, 1}, {108, 34}, {138, 48}, {175, 52}};
  // combed over from the parting on the picture's left
  Lock q; q.sway = 0.25; q.p = {{-46, -78, 58, 1, 40}, {-40, -108, 40, 0, 22}, {-8, -124, 34, 0, 22}, {36, -122, 24, 0, 28}, {76, -100, 6, 0, 36}, {98, -64, -6, 0, 32}, {100, -32, 0, 1, 34}, {82, -38, 40, 0, 58}, {48, -54, 74, 0, 78}, {4, -62, 88, 0, 88}, {-28, -68, 78, 0, 66}};
  q.shine = {{-26, -96, 52, 0, 34}, {14, -108, 42, 0, 38}, {56, -96, 26, 0, 46}, {30, -90, 52, 0, 60}, {-10, -86, 66, 0, 58}};
  q.strands = {{{-32, -76, 72, 0, 56}, {14, -96, 58, 0, 58}, {76, -78, 22, 0, 52}}, {{-6, -68, 86, 0, 80}, {36, -80, 66, 0, 70}, {86, -54, 18, 0, 50}}}; h.locks.push_back(q); return h;
}
inline Cast xi2026() {
  Cast c; c.name = "xi_jinping_2026"; c.body = {.wt = 66, .wm = 78, .wb = 76, .h = 200, .cr = 0.68, .ch = 0.14, .col = "#3b4152"}; c.hair = xiHair(); c.legs = 236; c.h = 1.0;
  c.eyeX = 31; c.eyeY = 3; c.eyeS = 0.86; c.browY = -2; c.mouthY = 5; c.browTop = -30; c.cut = {{{3.4, 0}, {2.0, 30}, {1.3, 45}, {0.8, 0}, {0.5, 0}}};
  c.outfit = formalSuit({.cloth = "#3b4152", .dark = "#20242f", .light = "#666e85", .tie = "#8e2233", .tieDark = "#5c1320", .tieLength = 0.55, .tieWidth = 12, .pin = "#d8322c"});
  c.extra = [](Canvas& k, double y, double p) {
    const Rgba crease("rgba(150,104,84,.55)"); for (int s : {-1, 1}) { vec3 a = onHead(s * 18.0, 34, y, p), b = onHead(s * 31.0, 46, y, p), e = onHead(s * 34.0, 57, y, p); if (b.z > 50 && e.z > 34) penStroke(k, {{a.x, a.y}, {b.x, b.y}, {e.x, e.y}}, crease, 2.8, 0.2); }
    vec3 n0 = onHead(-9, 35, y, p), n1 = onHead(0, 41, y, p), n2 = onHead(9, 35, y, p); if (std::fabs(y) < 1.15) penStroke(k, {{n0.x, n0.y}, {n1.x, n1.y}, {n2.x, n2.y}}, Rgba("rgba(110,70,58,.85)"), 3.6, 0.25);
    vec3 j0 = onHead(-30, 84, y, p, 104), j1 = onHead(0, 91, y, p, 104), j2 = onHead(30, 84, y, p, 104); if (std::fabs(y) < 0.5) penStroke(k, {{j0.x, j0.y}, {j1.x, j1.y}, {j2.x, j2.y}}, crease, 3, 0.2); };
  return c;
}
inline const bool xiAdded = addCast(xi2026());
}  // namespace lib
