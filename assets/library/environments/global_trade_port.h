// environment.global_trade_port: a container port by day. Quay y = 0 for z > -7, sea behind it, container stacks left (x < -3.4) and right (x > 4), a gantry crane over x = 0. Free space for the action: x -3..3.5, z -6..4.
#pragma once
#include "kit.h"
#include "../props/trade.h"

namespace lib {
using namespace rk;
struct Port { N node, sea; };
inline void portLight(World& w) { w.sun({0.5, 0.7, 0.55}); breathe(w, {.place = "sea", .strength = 0.7}); w.nearShadow = {{0, 1, -2}, 18}; w.farShadow = {{0, 0, -10}, 90, 260}; }
inline Port globalTradePort(bool stacks = true) {
  Port q; q.node = group(); N set = group(); rng r(5); Mat quay = surf("#a9a498", {.pattern = Pat::Paving, .w = 3, .h = 3}), yellow = surf("#e8b030", {.pattern = Pat::None}), blue = surf("#2f62a8", {.pattern = Pat::None, .rough = 0.6}), dark = surf("#30384a", {.pattern = Pat::None});
  set->add(slab({-40, -1.6, -7}, {40, 0, 14}, quay), slab({-40, 0, -7.2}, {40, 0.22, -6.8}, yellow)); for (int i = 0; i < 14; i++) set->add(mesh(cylinderGeo(0.2, 0.24, 0.5, 16), dark, {-26.0 + i * 4, 0.3, -6.4})); set->add(slab({-40, 0.004, 1.9}, {40, 0.012, 2.05}, yellow));
  q.sea = box({500, 0.1, 300}, {0, -1.0, -157}, surf("#2a7fa8", {.pattern = Pat::None, .rough = 0.25, .env = 0.25, .key = "sea"})); q.node->add(q.sea); std::vector<Put> foam; for (int i = 0; i < 160; i++) foam.push_back({{(r() - 0.5) * 90, -0.93, -9 - 70 * r()}, 0.5 + 1.2 * r()}); q.node->add(many(boxGeo(1.4, 0.02, 0.06), surf("#d8eef4", {.pattern = Pat::None}), foam, false));
  if (stacks) { const char* cols[] = {"#c8432f", "#2f8f86", "#e2a63a", "#3c62a8", "#8f4f8a", "#d9d2c2"}; const char* names[] = {"PACIFIC", "HARBOR", "ORIENT", "ATLAS", "BLUE BAY", "NORTH"}; for (double x : {-7.2, 7.6}) for (int z = 0; z < 3; z++) { int n = 3 + (z == 1); for (int y = 0; y < n; y++) { int k = (int)(r() * 6); N c = shippingContainer(cols[k], names[k]); c->pos = {x + (r() - 0.5) * 0.2, y * 2.52, -4.8 + z * 2.7}; q.node->add(c); } } }
  // the crane: four legs, a long boom out over the water, the cabin
  for (double x : {-4.4, 3.6}) for (double z : {-6.0, -1.6}) set->add(box({0.4, 11, 0.4}, {x, 5.5, z}, blue)); for (double x : {-4.4, 3.6}) set->add(box({0.36, 0.5, 4.8}, {x, 5.6, -3.8}, blue), box({0.4, 0.7, 24}, {x * 0.35 - 0.26, 11.2, -9}, blue)); for (double z : {-6.0, -1.6}) set->add(box({8.4, 0.6, 0.4}, {-0.4, 10.8, z}, blue)); for (int i = 0; i < 11; i++) set->add(box({2.9, 0.14, 0.14}, {-0.4, 11.2, -20.0 + i * 2.2}, blue)); set->add(box({1.3, 1.2, 1.6}, {-0.4, 10.1, -3.2}, surf("#f2efe6", {.pattern = Pat::None})), bar({-0.4, 15.5, -4}, {-0.4, 11.4, -20}, 0.1, dark), box({0.4, 4.6, 0.4}, {-0.4, 13.2, -4}, blue));
  q.node->add(bake(set)); return q;
}
}  // namespace lib
