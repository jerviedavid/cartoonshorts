// env.attic_bedroom: a small bedroom under the roof. Room x -3..3, z -3..2.6, floor y = 0, open toward +z.
//   bed along the back wall, pillow at x = -1.75, foot at x = 0.5      window x 1.2..2.4      doorway from the stairs: right wall, z -0.6..0.5
#pragma once
#include "kit.h"
#include "../props/props.h"

namespace lib {
using namespace rk;
struct BedroomOpt { bool night = true; bool tucked = true; };       // tucked: the blanket covers the bed; false: thrown back
struct Bedroom { N node, blanket, sleeper; Mat shade; vec3 head{-1.58, 0.93, -2.0}; void breath(double t) const { if (blanket) blanket->scl = {1, 1 + 0.035 * std::sin(t * 2.1), 1}; if (sleeper) sleeper->pos.y = head.y + 0.006 * std::sin(t * 2.1); } };
/** Any character asleep in the bed: a figure lying on its side, head to the left of the picture. */
inline void layDown(Bedroom& b, const std::string& person, const std::string& face = "asleep") {
  const double W = 460, H = 800, foot = 30, d = 2.2, s = UNIT * people::castOf(person).h, headY = people::castOf(person).legs + people::castOf(person).body.h + 95; FaceLight l; auto t = tex((int)(W * d), (int)(H * d), [&](Canvas& c) { c.clear(); Key k; k.face = face; k.pose = "relaxed"; k.yaw = 0.15; drawPerson(c, person, k, W / 2 * d, (H - foot) * d, d, false, l, 60); });
  auto m = uniqueMat("#ffffff", {.pattern = Pat::None, .side = Side::Double, .map = t, .blend = Blend::Card}); m->special = 1; m->castCol = {1, 1, 1}; auto p = mesh(planeGeo(W * s, H * s), m, {(headY + foot - H / 2) * s, 0, 0}, euler(0, 0, PI / 2 - 0.09)); p->cast = false; p->order = 4;
  b.sleeper = group({p}); b.sleeper->pos = b.head; b.sleeper->dynamic = true; b.node->add(b.sleeper);
}
inline const char* bedroomLook(bool night) { return night ? "roomNight" : "office"; }
inline void bedroomLight(World& w, bool night) {
  if (night) { w.lamps = {{{-2.45, 1.35, -2.0}, hex("#ffb45e"), 1.1, 6}, {{0.4, 2.4, 1.2}, hex("#8fa6ff"), 1.6, 6}}; w.look.face.cast = "#f0dfe0"; breathe(w, {.place = "room", .strength = 0.6}); }
  else { w.sun({0.45, 0.75, 0.6}); w.look.sun = {"#ffdcae", 2.6}; w.look.amb = {"#c3c4ea", 0.62}; w.look.face.cast = "#fff4e2"; breathe(w, {.place = "room", .strength = 0.6}); }
  w.nearShadow = {{0, 0.6, -1}, 10};
}
inline Bedroom atticBedroom(BedroomOpt o = {}) {
  Bedroom q; q.node = group(); N set = group();
  Mat wallM = surf("#7fa3a0", {.pattern = Pat::Planks, .w = 5, .h = 0.3}), floor = surf("#95603c", {.pattern = Pat::Planks, .w = 1.8, .h = 0.18}), wood = surf("#6f452b", {.pattern = Pat::Planks, .w = 1.4, .h = 0.16}), white = surf("#f2e8d4", {.pattern = Pat::None}), dark = surf("#4a2e22", {.pattern = Pat::None}), sheet = surf("#f7f2e6", {.pattern = Pat::None}), quilt = surf("#c2473b", {.pattern = Pat::None});
  set->add(box({6.4, 0.2, 6}, {0, -0.1, -0.2}, floor), box({6, 0.16, 0.06}, {0, 0.08, -2.97}, white)); set->add(wall(-3, 3, 0, 3.6, -3, {{1.2, 1.1, 2.4, 2.5}}, 0.2, wallM));
  { N s = group({wall(-3, 3, 0, 3.6, 0, {}, 0.1, wallM)}); s->pos = {-3, 0, 0}; s->rot = quat::axis({0, 1, 0}, PI / 2); set->add(s); N e = group({wall(-3, 3, 0, 3.6, 0, {{-0.6, 0, 0.5, 2.2}}, 0.1, wallM)}); e->pos = {3, 0, 0}; e->rot = quat::axis({0, 1, 0}, -PI / 2); set->add(e); for (double z : {-0.66, 0.56}) set->add(box({0.1, 2.3, 0.1}, {2.98, 1.15, z}, white)); set->add(box({0.1, 0.1, 1.3}, {2.98, 2.26, -0.05}, white), box({0.05, 2.4, 1.6}, {3.7, 1.2, 0}, surf(o.night ? "#1b1d48" : "#d9a868", {.pattern = Pat::None}))); }
  set->add(box({6.4, 0.12, 6}, {0, 3.62, -0.2}, surf("#d8c3a0", {.pattern = Pat::Planks, .w = 3, .h = 0.3}), {.cast = false})); for (double x : {-2.0, 0.0, 2.0}) set->add(box({0.16, 0.2, 5.6}, {x, 3.48, -0.2}, wood, {.cast = false}));
  for (double x : {1.2, 1.8, 2.4}) set->add(box({0.07, 1.5, 0.1}, {x, 1.8, -2.98}, white)); for (double y : {1.1, 1.8, 2.5}) set->add(box({1.34, 0.07, 0.1}, {1.8, y, -2.98}, white)); set->add(box({1.5, 0.06, 0.26}, {1.8, 1.05, -2.9}, white));
  if (o.night) { auto m = mesh(sphereGeo(0.55, 24, 16), surf("#fff3c8", {.pattern = Pat::None, .emit = 1.1, .fog = false}), {3.0, 4.6, -12}); set->add(m); }
  // bed
  set->add(box({2.7, 0.24, 1.3}, {-0.7, 0.32, -2.05}, wood, {.r = 0.02}), box({0.1, 1.25, 1.36}, {-2.08, 0.62, -2.05}, wood, {.r = 0.04}), box({0.1, 0.8, 1.36}, {0.68, 0.4, -2.05}, wood, {.r = 0.04}), box({2.6, 0.24, 1.22}, {-0.7, 0.53, -2.05}, sheet, {.r = 0.08})); { auto p = mesh(sphereGeo(1, 24, 14), sheet, {-1.7, 0.72, -2.06}); p->scl = {0.36, 0.12, 0.5}; set->add(p); }
  { Geo g = gridGeo(26, 30, [&](double u, double v) { const double x = lerp(-1.14, 0.62, u), a = PI * v, side = std::cos(a); double top = o.tucked ? 0.33 + 0.24 * smoothstep(0, 0.2, u) + 0.05 * std::sin(u * 7) - 0.26 * u : 0.05; return vec3{x, (o.tucked ? std::pow(std::sin(a), 0.55) : std::pow(std::sin(a), 0.2)) * top + 0.62 - (v < 0.03 || v > 0.97 ? 0.26 : 0) + 0.012 * std::sin(u * 40 + v * 9), -2.05 - side * 0.68}; }); if (!o.tucked) { g->translate(0, 0, 0); }
    Tex t = tex(512, 512, [](Canvas& c) { c.fillStyle("#c2473b"); c.fillRect(0, 0, 512, 512); for (int i = 0; i < 4; i++) for (int k = 0; k < 4; k++) { c.fillStyle((i + k) % 2 ? "#e9b44c" : "#3d6f8f"); c.fillRect(i * 128 + 16, k * 128 + 16, 96, 96); c.fillStyle("#f3e6c8"); c.beginPath(); c.arc(i * 128 + 64, k * 128 + 64, 22, 0, 2 * PI); c.fill(); } });
    q.blanket = group({mesh(g, surf("#ffffff", {.pattern = Pat::None, .side = Side::Double, .map = t, .local = true}))}); q.blanket->dynamic = true; q.node->add(q.blanket); }
  // nightstand with a lamp, rug, picture, chair
  set->add(box({0.5, 0.6, 0.5}, {-2.5, 0.3, -2.0}, wood, {.r = 0.02}), box({0.4, 0.2, 0.02}, {-2.5, 0.4, -1.74}, dark), mesh(cylinderGeo(0.08, 0.1, 0.04, 20), dark, {-2.5, 0.62, -2.0}), bar({-2.5, 0.62, -2.0}, {-2.5, 0.95, -2.0}, 0.03, dark, true)); q.shade = uniqueMat("#ffd68a", {.pattern = Pat::None, .emit = o.night ? 0.7 : 0.05, .side = Side::Double}); q.node->add(mesh(coneGeo(0.2, 0.24, 26, true), q.shade, {-2.5, 1.02, -2.0}));
  set->add(mesh(cylinderGeo(1, 1, 0.02, 48), surf("#d9a441", {.pattern = Pat::None}), {-0.3, 0.012, -0.5})); set->add(mesh(cylinderGeo(0.8, 0.8, 0.022, 48), surf("#2d807b", {.pattern = Pat::None}), {-0.3, 0.013, -0.5})); set->add(mesh(cylinderGeo(0.55, 0.55, 0.024, 48), surf("#f0dfbd", {.pattern = Pat::None}), {-0.3, 0.014, -0.5}));
  { Tex t = tex(300, 240, [](Canvas& c) { c.fillStyle("#f0dfbd"); c.fillRect(0, 0, 300, 240); c.fillStyle("#c9853c"); c.beginPath(); c.ellipse(150, 125, 95, 34, -0.3, 0, 2 * PI); c.fill(); c.strokeStyle("#5a3626"); c.lineWidth(7); c.stroke(); }); set->add(box({0.86, 0.7, 0.04}, {-0.6, 2.05, -2.96}, dark), decal(t, 0.74, 0.58, {-0.6, 2.05, -2.935})); }
  q.node->add(bake(set)); return q;
}
}  // namespace lib
