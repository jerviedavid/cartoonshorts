// env.doctor_office: a small surgery. Room x -3..3, z -2.6..2.6, floor y = 0, open toward +z. Two people fit at x -0.8 and 0.9, z = -0.6.
#pragma once
#include "kit.h"
#include "../props/props.h"

namespace lib {
using namespace rk;
inline void officeLight(World& w) { w.sun({0.45, 0.75, 0.6}); w.look.sun = {"#ffe6c4", 2.5}; w.look.amb = {"#c3cdee", 0.66}; w.look.face.cast = "#fff6e8"; breathe(w, {.place = "room", .strength = 0.4}); w.nearShadow = {{0, 0.8, -0.6}, 9}; }
inline N doctorOffice() {
  N out = group(), set = group(); Mat mint = surf("#8fc7b4"), low = surf("#e9e4d3", {.pattern = Pat::Block, .w = 0.2, .h = 0.2}), floor = surf("#cfd6dc", {.pattern = Pat::Paving, .w = 0.6, .h = 0.6}), white = surf("#f6f3ea", {.pattern = Pat::None}), wood = surf("#a5683a", {.pattern = Pat::Planks, .w = 1.6, .h = 0.18}), dark = surf("#3a3f55", {.pattern = Pat::None}), blue = surf("#2f6f9c", {.pattern = Pat::None, .rough = 0.5});
  set->add(box({6.4, 0.2, 6}, {0, -0.1, 0}, floor), box({6, 1.2, 0.05}, {0, 0.6, -2.58}, low), box({6, 0.07, 0.09}, {0, 1.22, -2.56}, white)); set->add(wall(-3, 3, 0, 3.5, -2.6, {{-2.7, 1.45, -1.5, 2.75}}, 0.2, mint)); for (double x : {-3.05, 3.05}) set->add(box({0.1, 3.5, 6}, {x, 1.75, 0}, mint)); set->add(box({6.4, 0.12, 6}, {0, 3.55, 0}, surf("#f6f3ea", {.pattern = Pat::None, .emit = 0.55, .key = "lit"}), {.cast = false}));
  for (double x : {-2.7, -2.1, -1.5}) set->add(box({0.07, 1.36, 0.1}, {x, 2.1, -2.58}, white)); for (double y : {1.45, 2.1, 2.75}) set->add(box({1.28, 0.07, 0.1}, {-2.1, y, -2.58}, white)); set->add(box({9, 6, 0.1}, {-4, 2.4, -7}, surf("#a9cdf0", {.pattern = Pat::None, .emit = 0.35})));
  Tex chart = tex(420, 640, [](Canvas& c) { c.fillStyle("#fffdf4"); c.fillRect(0, 0, 420, 640); c.fillStyle("#23202c"); c.textAlign("center"); const char* l[] = {"Z", "Z Z", "S L E", "E P I N G", "B A K E R S"}; double s[] = {190, 130, 92, 62, 44}, y = 170; for (int i = 0; i < 5; i++) { c.font("ArchivoBlack-Regular", s[i]); c.fillText(l[i], 210, y); y += s[i] * 0.55 + 50; } });
  set->add(box({0.86, 1.28, 0.03}, {0.05, 2.2, -2.57}, dark), decal(chart, 0.8, 1.22, {0.05, 2.2, -2.55}));
  set->add(box({1.2, 0.95, 0.5}, {2.2, 0.48, -2.3}, white, {.r = 0.02}), box({1.26, 0.05, 0.56}, {2.2, 0.97, -2.3}, wood)); for (double x : {1.9, 2.5}) set->add(box({0.52, 0.8, 0.02}, {x, 0.48, -2.04}, surf("#dfe5ea", {.pattern = Pat::None}), {.r = 0.01}), mesh(sphereGeo(0.03, 10, 8), steel(), {x + 0.18, 0.55, -2.02}));
  const char* cols[] = {"#c8372c", "#e9b44c", "#2f6f9c", "#3f8f6b"}; for (int i = 0; i < 4; i++) set->add(mesh(cylinderGeo(0.07, 0.07, 0.2, 18), surf(cols[i], {.pattern = Pat::None, .rough = 0.3, .env = 0.15}), {1.8 + i * 0.24, 1.1, -2.3}), mesh(cylinderGeo(0.075, 0.075, 0.04, 18), white, {1.8 + i * 0.24, 1.22, -2.3}));
  set->add(box({1.5, 0.6, 0.6}, {2.3, 1.95, -2.4}, white, {.r = 0.02})); { Tex t = tex(128, 128, [](Canvas& c) { c.clear(); c.fillStyle("#d8382a"); c.fillRect(48, 14, 32, 100); c.fillRect(14, 48, 100, 32); }); set->add(decal(t, 0.36, 0.36, {2.3, 1.95, -2.095})); }
  set->add(box({1.7, 0.14, 0.66}, {-2.0, 0.72, -1.7}, blue, {.r = 0.05})); for (double x : {-2.7, -1.3}) set->add(box({0.07, 0.68, 0.5}, {x, 0.34, -1.7}, steel()));
  out->add(bake(set)); out->add(planter({-2.6, 0, -0.5}, 0.6, 0, 4)); return out;
}
}  // namespace lib
