// environment.neutral_meeting_room: a plain negotiation room. Table x -1.7..1.7, z -0.75..0.15, top y = 0.78. Two chairs behind it: seat people with sitAt(-0.8) and sitAt(0.8). US flag left, Chinese flag right. Open toward +z.
#pragma once
#include "us_presidential_office.h"

namespace lib {
using namespace rk;
/** Somebody at the table: the legs are under it. Give this to the Actor and use standing poses. turn: where the body faces. */
inline ActorOpt sitAt(double x, double turn = 0) { return {.at = {x, -0.36, -1.15}, .base = turn, .groundShadow = false}; }
inline N neutralMeetingRoom() {
  N out = group(), set = group(); Mat wallM = surf("#6f8f98", {.pattern = Pat::Block, .w = 2.0, .h = 1.3}), low = surf("#8a5a3a", {.pattern = Pat::Planks, .w = 3, .h = 0.26}), floor = surf("#565f78", {.pattern = Pat::Speckle}), wood = surf("#9a6238", {.pattern = Pat::Planks, .w = 2.4, .h = 0.22}), dark = surf("#33363f", {.pattern = Pat::None}), white = surf("#f4efe2", {.pattern = Pat::None}), leather = surf("#2c3344", {.pattern = Pat::None, .rough = 0.6});
  set->add(box({11, 0.2, 10}, {0, -0.1, 1}, floor), box({11, 4.4, 0.3}, {0, 2.2, -3.2}, wallM), box({11, 1.05, 0.08}, {0, 0.52, -3.02}, low), box({11, 0.08, 0.12}, {0, 1.08, -3.0}, white), box({11, 0.12, 10}, {0, 4.3, 1}, white, {.cast = false})); for (double x : {-1.6, 0.0, 1.6}) set->add(box({1.1, 0.05, 0.4}, {x, 4.2, -0.6}, surf("#fff6dc", {.pattern = Pat::None, .emit = 1.0}), {.cast = false}));
  set->add(box({3.4, 0.08, 0.95}, {0, 0.74, -0.3}, wood, {.r = 0.03}), box({3.0, 0.6, 0.06}, {0, 0.4, 0.02}, low)); for (double x : {-1.4, 1.4}) set->add(box({0.12, 0.7, 0.7}, {x, 0.35, -0.3}, dark)); for (double x : {-0.8, 0.8}) set->add(box({0.78, 0.98, 0.14}, {x, 1.0, -1.45}, leather, {.r = 0.06}), box({0.76, 0.14, 0.6}, {x, 0.5, -1.2}, leather, {.r = 0.05}));
  for (double x : {-1.3, 1.3}) set->add(mesh(cylinderGeo(0.035, 0.03, 0.13, 16), surf("#cfe6ee", {.pattern = Pat::None, .rough = 0.1, .env = 0.3}), {x, 0.845, -0.2}));
  out->add(bake(set)); N a = usFlag(1), b = chinaFlag(-1); a->pos = {-2.05, 0, -2.4}; b->pos = {2.05, 0, -2.4}; out->add(a); out->add(b); return out;
}
}  // namespace lib
