// environment.chinese_government_hall: a great state hall. Red carpet down the middle, red columns with gold feet, mountain painting, lectern at (0, 0, -1.2), four flags. Speaker (0, 0, -1.7). Open toward +z.
#pragma once
#include "us_presidential_office.h"

namespace lib {
using namespace rk;
inline N chineseGovernmentHall(bool lectern = true) {
  N out = group(), set = group(); Mat red = surf("#a8251f", {.pattern = Pat::None, .rough = 0.5}), gold = surf("#d9a441", {.pattern = Pat::None, .rough = 0.4, .env = 0.2}), cream = surf("#ecd9ae", {.pattern = Pat::None}), stone = surf("#c9b48c", {.pattern = Pat::Paving, .w = 1.2, .h = 1.2, .rough = 0.5}), carpet = surf("#c22a24", {.pattern = Pat::None}), wood = surf("#6d2f1f", {.pattern = Pat::Planks, .w = 2, .h = 0.2});
  set->add(box({16, 0.2, 14}, {0, -0.1, 1}, stone), box({2.6, 0.02, 12}, {0, 0.01, 1}, carpet), box({16, 6.4, 0.3}, {0, 3.2, -4.2}, cream)); for (double x : {-1.34, 1.34}) set->add(box({0.09, 0.024, 12}, {x, 0.012, 1}, gold)); set->add(box({16, 0.16, 14}, {0, 6.2, 1}, red, {.cast = false}));
  for (int i = 0; i < 7; i++) set->add(box({16, 0.2, 0.14}, {0, 6.05, -3.6 + i * 1.6}, gold, {.cast = false})); for (int i = 0; i < 9; i++) set->add(box({0.14, 0.2, 14}, {-6.4 + i * 1.6, 6.05, 1}, gold, {.cast = false}));
  for (double x : {-5.6, -3.1, 3.1, 5.6}) for (double z : {-3.4, 0.2}) { if (std::fabs(x) < 4 && z > 0) continue; set->add(mesh(cylinderGeo(0.3, 0.32, 6.2, 28), red, {x, 3.1, z}), mesh(cylinderGeo(0.36, 0.44, 0.34, 28), gold, {x, 0.17, z}), mesh(cylinderGeo(0.42, 0.34, 0.3, 28), gold, {x, 5.85, z})); }
  { auto t = tex(1400, 700, [](Canvas& c) { auto g = c.createLinearGradient(0, 0, 0, 700); g.addColorStop(0, "#f3d9a0").addColorStop(1, "#f6ead0"); c.fillStyle(g); c.fillRect(0, 0, 1400, 700); ell(c, 1060, 170, 74, 74, 0, fillInk(Rgba("#d8452f"))); const char* col[] = {"#a9c2b8", "#6f9c94", "#3f7470"}; rng r(6); for (int k = 0; k < 3; k++) { Pts p{{-20, 720, 1}}; for (int i = 0; i <= 14; i++) p.push_back({i * 100.0, 360.0 + k * 110 - (i % 2 ? 150 - k * 25 : 20) * (0.6 + 0.7 * r())}); p.push_back({1420, 720, 1}); curve(c, p); paint(c, fillInk(Rgba(col[k]))); } }); set->add(box({5.0, 2.6, 0.08}, {0, 3.35, -4.0}, gold)); out->add(decal(t, 4.8, 2.4, {0, 3.35, -3.95})); }
  if (lectern) { set->add(box({1.05, 1.0, 0.5}, {0, 0.5, -1.15}, wood, {.r = 0.02}), box({1.2, 0.07, 0.64}, {0, 1.03, -1.13}, gold, {.r = 0.02})); auto t = tex(256, 256, [](Canvas& c) { c.clear(); ell(c, 128, 128, 110, 110, 0, bothInk(Rgba("#a8251f"), Rgba("#e6b450"), 14)); c.fillStyle("#ffd83a"); starPath(c, 128, 128, 74); c.fill(); }); out->add(decal(t, 0.52, 0.52, {0, 0.56, -0.895})); for (double x : {-0.16, 0.16}) set->add(bar({x, 1.06, -1.1}, {x * 0.6, 1.3, -1.24}, 0.016, surf("#22242c", {.pattern = Pat::None}), true), mesh(sphereGeo(0.032, 12, 8), surf("#22242c", {.pattern = Pat::None}), {x * 0.6, 1.31, -1.24})); }
  out->add(bake(set)); for (double x : {-2.3, 2.3}) { N f = chinaFlag(x > 0 ? -1 : 1); f->pos = {x, 0, -2.9}; f->scl = {1.15, 1.15, 1.15}; out->add(f); } return out;
}
}  // namespace lib
