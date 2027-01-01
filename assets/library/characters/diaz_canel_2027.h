// character.diaz_canel_2027: documentary caricature of Miguel Díaz-Canel. Actor name "diaz_canel_2027".
// Short swept-back silver hair with receding temples, dark heavy brows, full cheeks; charcoal suit, white shirt, navy tie.
#pragma once
#include "formal_suit.h"

namespace lib {
inline Hair diazHair() {
  Hair h; h.on = true; h.col = "#c9c8cc"; h.dark = "#8b8a94"; h.hi = "#eeedf0"; h.volume = 4; h.top = 3;
  h.line = {{-175, 44}, {-135, 40}, {-106, 28}, {-90, 12, 1}, {-80, 12, 1}, {-76, -16}, {-68, -42}, {-54, -54}, {-40, -62, 1}, {-20, -74}, {0, -64, 1}, {20, -74}, {40, -62, 1}, {54, -54}, {68, -42}, {76, -16}, {80, 12, 1}, {90, 12, 1}, {106, 28}, {135, 40}, {175, 44}};
  Lock q; q.sway = 0.15; q.p = {{-80, -50, 40, 1, 30}, {-82, -88, 34, 0, 10}, {-50, -112, 30, 0, 14}, {-6, -118, 30, 0, 22}, {40, -114, 20, 0, 30}, {76, -92, 6, 0, 30}, {84, -58, 2, 1, 30}, {60, -62, 34, 0, 58}, {28, -76, 58, 0, 76}, {0, -68, 66, 1, 80}, {-30, -76, 60, 0, 70}, {-62, -64, 42, 0, 54}};
  q.shine = {{-54, -90, 40, 0, 30}, {-16, -104, 38, 0, 36}, {34, -100, 28, 0, 42}, {20, -90, 46, 0, 60}, {-34, -86, 50, 0, 50}};
  q.strands = {{{-60, -66, 50, 0, 48}, {-46, -94, 40, 0, 32}, {-16, -108, 36, 0, 32}}, {{-18, -74, 66, 0, 66}, {4, -96, 48, 0, 46}, {34, -106, 24, 0, 34}}, {{30, -74, 54, 0, 66}, {56, -82, 34, 0, 48}, {76, -76, 8, 0, 34}}}; h.locks.push_back(q);
  h.strands = {{{-86, -22, 0}, {-90, -4, 0}, {-94, 16, 0}}, {{86, -22, 0}, {90, -4, 0}, {94, 16, 0}}}; return h;
}
inline Cast diazCanel2027() {
  Cast c; c.name = "diaz_canel_2027"; c.body = {.wt = 68, .wm = 82, .wb = 80, .h = 204, .cr = 0.68, .ch = 0.14, .col = "#33363f"}; c.hair = diazHair(); c.legs = 242; c.h = 1.03;
  c.eyeX = 30; c.eyeY = 2; c.eyeS = 0.9; c.browY = 1; c.mouthY = 6; c.browTop = -28; c.cut = {{{2.8, 0}, {2.0, 25}, {1.6, 45}, {0.9, 0}, {0.6, 8}}};
  c.outfit = formalSuit({.cloth = "#33363f", .dark = "#1c1e25", .light = "#5b606e", .tie = "#1f3f7a", .tieDark = "#12264d", .tieLength = 0.72, .tieWidth = 12, .pin = "#d8322c"});
  c.extra = [](Canvas& k, double y, double p) {
    const Rgba brow("rgba(72,64,66,.92)"), crease("rgba(150,104,84,.6)");
    for (int s : {-1, 1}) {
      vec3 u = onHead(s * 13.0, -25, y, p), v = onHead(s * 30.0, -31, y, p), w = onHead(s * 47.0, -24, y, p); if (u.z > 40 && w.z > 40) penStroke(k, {{u.x, u.y}, {v.x, v.y}, {w.x, w.y}}, brow, 6.5, 0.3);
      vec3 a = onHead(s * 18.0, 33, y, p), b = onHead(s * 32.0, 45, y, p), e = onHead(s * 36.0, 60, y, p); if (b.z > 50 && e.z > 34) penStroke(k, {{a.x, a.y}, {b.x, b.y}, {e.x, e.y}}, crease, 3, 0.2);
    }
    vec3 n0 = onHead(-8, 34, y, p), n1 = onHead(0, 42, y, p), n2 = onHead(9, 35, y, p); if (std::fabs(y) < 1.15) penStroke(k, {{n0.x, n0.y}, {n1.x, n1.y}, {n2.x, n2.y}}, Rgba("rgba(110,70,58,.85)"), 3.6, 0.25);
    vec3 j0 = onHead(-26, 86, y, p, 104), j1 = onHead(0, 93, y, p, 104), j2 = onHead(26, 86, y, p, 104); if (std::fabs(y) < 0.5) penStroke(k, {{j0.x, j0.y}, {j1.x, j1.y}, {j2.x, j2.y}}, crease, 2.8, 0.2); };
  return c;
}
inline const bool diazAdded = addCast(diazCanel2027());
}  // namespace lib
