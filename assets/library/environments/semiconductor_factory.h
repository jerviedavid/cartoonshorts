// environment.semiconductor_factory: a white clean room with chip machines behind glass, yellow light at the back, a raised test table at (0, 0.9, -0.6). Open toward +z.
#pragma once
#include "us_presidential_office.h"

namespace lib {
using namespace rk;
inline N semiconductorFactory() {
  N out = group(), set = group(); Mat white = surf("#eef2f5", {.pattern = Pat::None, .rough = 0.5}), wallM = surf("#dfe7ee", {.pattern = Pat::Block, .w = 1.5, .h = 1.5}), floor = surf("#c6d0da", {.pattern = Pat::Paving, .w = 0.7, .h = 0.7, .rough = 0.35}), teal = surf("#2f8f9c", {.pattern = Pat::None, .rough = 0.5}), dark = surf("#273347", {.pattern = Pat::None, .rough = 0.4}), amber = surf("#ffc24a", {.pattern = Pat::None, .emit = 0.75}), blue = surf("#58c8ff", {.pattern = Pat::None, .emit = 1.1});
  set->add(box({14, 0.2, 11}, {0, -0.1, 1}, floor), box({14, 5, 0.3}, {0, 2.5, -4.4}, wallM), box({14, 0.14, 11}, {0, 4.7, 1}, white, {.cast = false})); for (int i = 0; i < 5; i++) set->add(box({1.7, 0.05, 6}, {-4.8 + i * 2.4, 4.6, -0.6}, surf("#fffdf2", {.pattern = Pat::None, .emit = 1.0}), {.cast = false}));
  for (int i = 0; i < 4; i++) { double x = -4.5 + i * 3; set->add(box({2.3, 2.7, 1.3}, {x, 1.35, -3.4}, white, {.r = 0.08}), box({1.6, 1.05, 0.05}, {x - 0.15, 1.75, -2.73}, dark, {.r = 0.02}), box({1.44, 0.89, 0.05}, {x - 0.15, 1.75, -2.71}, amber), box({2.3, 0.14, 0.04}, {x, 0.55, -2.74}, teal), box({0.24, 0.5, 0.04}, {x + 0.9, 1.75, -2.73}, dark), box({0.16, 0.08, 0.05}, {x + 0.9, 1.88, -2.71}, blue)); auto d = cylinderGeo(0.3, 0.3, 0.03, 36); d->rotateX(PI / 2); set->add(mesh(d, steel("#b9a4d8"), {x - 0.15, 1.75, -2.67})); }
  set->add(box({1.5, 0.12, 0.9}, {0, 0.84, -0.6}, white, {.r = 0.03}), box({1.52, 0.05, 0.92}, {0, 0.76, -0.6}, teal), box({0.5, 0.74, 0.5}, {0, 0.37, -0.6}, dark, {.r = 0.03})); out->add(bake(set)); return out;
}
}  // namespace lib
