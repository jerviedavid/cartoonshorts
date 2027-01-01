// environment.soybean_farm: rows of soy running to the horizon, red barn, silo, a dirt track at x = 0. Person on the track (0, 0, -1..1). View toward -z.
#pragma once
#include "kit.h"
#include "../props/trade.h"

namespace lib {
using namespace rk;
inline void farmLight(World& w) { w.sun({0.6, 0.6, 0.55}); breathe(w, {.place = "field"}); w.nearShadow = {{0, 0.5, -1}, 12}; w.farShadow = {{0, 0, -30}, 110, 360}; }
inline N soybeanFarm() {
  N out = group(), set = group(); rng r(8); Mat grass = surf("#7f9a3c", {.pattern = Pat::Grass}), earth = surf("#a9794a", {.pattern = Pat::Dirt}), red = surf("#b5362c", {.pattern = Pat::Planks, .w = 4, .h = 0.3}), white = surf("#f4efe2", {.pattern = Pat::None}), roof = surf("#5b6478", {.pattern = Pat::Siding, .w = 1, .h = 0.4}), tin = surf("#c3ccd6", {.pattern = Pat::Siding, .w = 1, .h = 0.5, .rough = 0.5});
  set->add(box({700, 0.4, 700}, {0, -0.2, 0}, grass), box({2.2, 0.4, 300}, {0, -0.185, -140}, earth)); std::vector<Put> soil, a, b; auto leaf = geometry(); for (int i = 0; i < 5; i++) { auto s = icoGeo(0.17, 1); s->scale(1, 0.7, 1); s->translate(std::cos(i * 1.257) * 0.15, 0.22 + 0.13 * (i % 2), std::sin(i * 1.257) * 0.15); leaf->add(*s); } for (double s : {-1., 1.}) for (int k = 0; k < 9; k++) { double x = s * (1.75 + k * 0.95); set->add(box({0.5, 0.14, 70}, {x, 0.03, -31}, earth)); for (int i = 0; i < 58; i++) { double z = 3.4 - i * (0.5 + i * 0.008); (r() < 0.5 ? a : b).push_back({{x + (r() - 0.5) * 0.1, 0.08, z}, 0.85 + 0.4 * r(), r() * 6}); } } out->add(many(leaf, surf("#5f9a34", {.pattern = Pat::None}), a), many(leaf, surf("#86b53e", {.pattern = Pat::None}), b));
  N barn = group(); barn->add(box({7, 4, 6}, {0, 2, 0}, red), box({2.2, 2.9, 0.1}, {0, 1.45, 3.02}, white), box({2.0, 2.7, 0.1}, {0, 1.4, 3.05}, red)); for (double s : {-1., 1.}) barn->add(box({4.5, 0.16, 6.6}, {s * 1.95, 5.05, 0}, roof, {.rot = {0, 0, -s * 0.55}}), bar({-0.95 * s, 0.1, 3.12}, {0.95 * s, 2.7, 3.12}, 0.12, white)); { Shape g; g.p = {{-3.5, 4}, {3.5, 4}, {0, 6.15}}; auto e = extrudeGeo(g, {.depth = 5.9}); e->translate(0, 0, -2.95); barn->add(mesh(e, red)); } barn->pos = {-7.5, 0, -17}; barn->rot = quat::axis({0, 1, 0}, 0.35); set->add(barn); set->add(mesh(cylinderGeo(1.5, 1.5, 7, 30), tin, {-2.6, 3.5, -20}), mesh(sphereGeo(1.5, 28, 12, 0, 2 * PI, 0, PI / 2), tin, {-2.6, 7, -20}));
  out->add(bake(set)); for (int i = 0; i < 9; i++) out->add(tree({(i % 2 ? 1 : -1) * (13 + 9 * r()), 0, -24.0 - 7 * i}, {.h = 6 + 2 * r(), .seed = i + 3., .detail = 0.4})); return out;
}
}  // namespace lib
