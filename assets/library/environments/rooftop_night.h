// env.rooftop_night: a flat roof over the town with a big moon. Roof x -5..5, z -4..4, surface y = 0, view toward -z. Patch with a hole at (0.55, 0, -0.5).
#pragma once
#include "kit.h"
#include "../props/props.h"

namespace lib {
using namespace rk;
inline void rooftopLight(World& w) { w.look.face.cast = "#f1e6ee"; w.look.moon = 0; breathe(w, {.place = "city", .time = "night", .strength = 0.6}); w.lamps = {{{-1.6, 1.9, 0.9}, hex("#ffc070"), 1.1, 6}}; w.nearShadow = {{0, 0.6, -0.3}, 12}; }
inline N rooftop() {
  N out = group(), set = group(); rng r(9); Mat felt = surf("#6d6f86", {.pattern = Pat::Speckle}), brick = surf("#a04c36", {.pattern = Pat::Brick, .w = 0.34, .h = 0.11}), cap = surf("#cdbf9f", {.pattern = Pat::None}), wood = surf("#b98a58", {.pattern = Pat::Planks, .w = 1.2, .h = 0.16}), dark = surf("#2c2a3c", {.pattern = Pat::None}), iron = surf("#59647c", {.pattern = Pat::None, .rough = 0.5});
  set->add(box({10, 0.3, 8}, {0, -0.15, 0}, felt)); for (int i = 0; i < 6; i++) set->add(box({10, 0.012, 0.05}, {0, 0.006, -3.6 + i * 1.4}, dark)); set->add(box({10.4, 0.75, 0.3}, {0, 0.3, -4.1}, brick), box({10.6, 0.1, 0.44}, {0, 0.72, -4.1}, cap)); for (double x : {-5.1, 5.1}) set->add(box({0.3, 0.75, 8}, {x, 0.3, 0}, brick), box({0.44, 0.1, 8.2}, {x, 0.72, 0}, cap));
  set->add(box({0.9, 2.1, 0.8}, {2.9, 1.05, -2.6}, brick), box({1.1, 0.14, 1.0}, {2.9, 2.15, -2.6}, cap)); for (double x : {2.7, 3.1}) set->add(mesh(cylinderGeo(0.12, 0.14, 0.45, 18), surf("#c8693f", {.pattern = Pat::None}), {x, 2.42, -2.6}));
  set->add(box({1.3, 1.1, 1.3}, {-3.4, 0.55, -2.4}, iron, {.r = 0.03})); { auto f = cylinderGeo(0.45, 0.45, 0.06, 30); f->rotateX(PI / 2); set->add(mesh(f, dark, {-3.4, 0.55, -1.73})); }
  set->add(mesh(circleGeo(0.42, 14), dark, {0.55, 0.014, -0.5}, euler(-PI / 2, 0, 0))); for (int i = 0; i < 4; i++) set->add(box({1.15, 0.045, 0.17}, {0.55 + (r() - 0.5) * 0.1, 0.04 + (i == 3 ? 0.04 : 0), -0.82 + i * 0.2}, wood, {.r = 0.008, .rot = {0, (r() - 0.5) * 0.16, 0}})); for (int i = 0; i < 3; i++) set->add(box({1.2, 0.045, 0.17}, {-1.7, 0.03 + i * 0.05, -1.4 + i * 0.03}, wood, {.r = 0.008, .rot = {0, 0.4 + i * 0.12, 0}}));
  out->add(bake(set)); { N t = waterTower({-2.6, -1.2, -9}, 1.1); out->add(t); } double x[] = {-26, -15, -7, 3, 12, 22, 33}, h[] = {26, 38, 24, 33, 21, 40, 27}; for (int i = 0; i < 7; i++) out->add(tower({x[i], -22, -48.0 - (i % 3) * 14}, 8, 8, h[i] + 6, i % 4));
  std::vector<Put> lit; for (int i = 0; i < 90; i++) { int k = (int)(r() * 7); lit.push_back({{x[k] + (std::floor(r() * 7) - 3) * 1.0, -14 + std::floor(r() * 26) * 1.0, -48.0 - (k % 3) * 14 + 4.06}}); } out->add(many(boxGeo(0.62, 0.55, 0.04), surf("#ffd27a", {.pattern = Pat::None, .emit = 1.0}), lit, false));
  auto m = mesh(circleGeo(9, 64), surf("#fff2c4", {.pattern = Pat::None, .emit = 0.75, .unlit = true, .fog = false}), {4, 47, -120}); m->cast = false; out->add(m); return out;
}
}  // namespace lib
