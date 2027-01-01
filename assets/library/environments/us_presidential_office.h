// environment.us_presidential_office: a stylised oval office. Curved cream wall, three tall windows with gold curtains, dark desk (top y = 0.84, x -1.1..1.1, z -1.5..-0.8), two flags, blue carpet with stars.
// People: behind the desk (0, 0, -1.85), in front of it z -0.2..1.2. Open toward +z.
#pragma once
#include "kit.h"
#include "../props/trade.h"

namespace lib {
using namespace rk;
/** Bright even room light for all government sets. */
inline void stateRoomLight(World& w) { w.sun({0.4, 0.75, 0.65}); w.look.sun = {"#ffe4bd", 2.5}; w.look.amb = {"#c3c8ec", 0.62}; w.look.face.cast = "#fff4e6"; breathe(w, {.place = "room", .strength = 0.4}); w.nearShadow = {{0, 0.9, -1}, 10}; }
inline N presidentialOffice() {
  N out = group(), set = group(); Mat cream = surf("#efdfb8", {.pattern = Pat::None, .side = Side::Double}), white = surf("#faf5e8", {.pattern = Pat::None}), gold = surf("#d8a336", {.pattern = Pat::None}), wood = surf("#6d3a22", {.pattern = Pat::Planks, .w = 2, .h = 0.24}), dark = surf("#4a2416", {.pattern = Pat::None}), sky = surf("#a9cdf0", {.pattern = Pat::None, .emit = 0.45}), green = surf("#5f8f4a", {.pattern = Pat::None});
  const double R = 4.6; auto on = [&](double a, double r = 0) { return vec3{std::sin(a) * (R - r), 0, 0.4 - std::cos(a) * (R - r)}; }; auto wallG = gridGeo(60, 1, [&](double u, double v) { vec3 p = on(lerp(-1.75, 1.75, u)); p.y = v * 4.2; return p; }); set->add(mesh(wallG, cream));
  set->add(mesh(cylinderGeo(R + 0.1, R + 0.1, 0.1, 72), surf("#c9a878", {.pattern = Pat::Planks, .w = 1.4, .h = 0.14}), {0, -0.05, 0.4}), box({11, 0.12, 11}, {0, 4.26, 0}, white, {.cast = false}));
  for (double a : {-0.62, 0.0, 0.62}) { N g = group(); g->add(box({1.12, 2.7, 0.05}, {0, 1.95, 0.02}, sky), box({1.12, 0.6, 0.04}, {0, 0.95, 0.05}, green)); for (double x : {-0.56, 0.0, 0.56}) g->add(box({0.07, 2.7, 0.08}, {x, 1.95, 0.08}, white)); for (double y : {0.62, 1.4, 2.2, 3.28}) g->add(box({1.2, 0.07, 0.08}, {0, y, 0.08}, white)); for (double s : {-1., 1.}) for (int i = 0; i < 4; i++) g->add(mesh(cylinderGeo(0.07, 0.09, 3.2, 12), gold, {s * (0.62 + i * 0.1), 1.75, 0.14 + 0.03 * (i % 2)})); g->add(box({2.05, 0.4, 0.24}, {0, 3.45, 0.16}, gold, {.r = 0.06})); g->pos = on(a); g->rot = quat::axis({0, 1, 0}, -a); set->add(g); }
  for (int i = 0; i < 44; i++) { double a = -1.72 + i * 0.08; vec3 p = on(a, 0.04); set->add(box({0.4, 0.2, 0.05}, {p.x, 0.1, p.z}, white, {.rot = {0, -a, 0}}), box({0.4, 0.16, 0.12}, {p.x, 4.1, p.z}, white, {.rot = {0, -a, 0}})); }
  { auto t = tex(1024, 1024, [](Canvas& c) { c.clear(); ell(c, 512, 512, 500, 500, 0, fillInk(Rgba("#e9d9ae"))); ell(c, 512, 512, 462, 462, 0, fillInk(Rgba("#2f4f8f"))); ell(c, 512, 512, 300, 300, 0, fillInk(Rgba("#3d62a8"))); c.fillStyle("#f3e6c4"); for (int i = 0; i < 24; i++) { double a = i * PI / 12; starPath(c, 512 + std::cos(a) * 382, 512 + std::sin(a) * 382, 30); c.fill(); } starPath(c, 512, 512, 190); c.fill(); }); out->add(decal(t, 5.4, 4.2, {0, 0.008, 0.6}, {.rot = {-PI / 2, 0, 0}})); }
  set->add(box({2.3, 0.08, 0.86}, {0, 0.8, -1.15}, wood, {.r = 0.02}), box({2.1, 0.7, 0.05}, {0, 0.42, -0.78}, wood)); for (double x : {-0.82, 0.82}) set->add(box({0.5, 0.74, 0.7}, {x, 0.39, -1.15}, wood, {.r = 0.01})); for (int i = 0; i < 3; i++) set->add(box({0.58, 0.52, 0.03}, {-0.68 + i * 0.68, 0.43, -0.745}, dark, {.r = 0.01}));
  set->add(box({0.5, 0.03, 0.03}, {0.86, 0.86, -0.85}, gold), mesh(cylinderGeo(0.09, 0.12, 0.05, 20), gold, {-0.9, 0.87, -1.3}), bar({-0.9, 0.87, -1.3}, {-0.9, 1.22, -1.3}, 0.03, gold, true), mesh(coneGeo(0.17, 0.2, 24, true), surf("#f3e6c4", {.pattern = Pat::None, .emit = 0.3, .side = Side::Double}), {-0.9, 1.3, -1.3}));
  out->add(bake(set)); for (double s : {-1., 1.}) { N f = usFlag(s > 0 ? -1 : 1); f->pos = {s * 1.95, 0, -2.5}; out->add(f); } return out;
}
}  // namespace lib
