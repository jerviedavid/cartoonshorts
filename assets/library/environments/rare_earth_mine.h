// environment.rare_earth_mine: an open pit with terraces, a conveyor that drops ore on a heap, a flat yard in front. Yard y = 0, free x -3.5..3.5, z -3..4. View toward -z.
#pragma once
#include "kit.h"
#include "../props/trade.h"

namespace lib {
using namespace rk;
inline void mineLight(World& w) { w.sun({0.55, 0.6, 0.5}); breathe(w, {.place = "desert", .strength = 0.55}); w.nearShadow = {{0, 0.8, -0.5}, 14}; w.farShadow = {{0, 0, -20}, 90, 300}; }
inline N rareEarthMine() {
  N out = group(), set = group(); rng r(11); Mat dirt = surf("#b9835a", {.pattern = Pat::Dirt}), iron = surf("#e0a030", {.pattern = Pat::None, .rough = 0.6}), dark = surf("#3a4254", {.pattern = Pat::None}); set->add(box({300, 0.4, 60}, {0, -0.2, 6}, dirt)); const char* cols[] = {"#c08a5e", "#a8714c", "#c9986a", "#99664a", "#b98560", "#8a5a44"};
  for (int i = 0; i < 6; i++) { std::vector<std::vector<vec3>> rings; for (int k = 0; k < 3; k++) { std::vector<vec3> ring; for (int j = 0; j <= 40; j++) { double a = lerp(-1.45, 1.45, j / 40.0), R = 15 + i * 5.2 + (k ? (k == 1 ? 1.1 : 5.4) : 0) + 0.7 * std::sin(j * 1.3 + i * 2); ring.push_back({std::sin(a) * R * 1.25, (k ? i + 1 : i) * 2.3, 3 - std::cos(a) * R}); } rings.push_back(ring); } set->add(mesh(loftGeo(rings, false, 30), surf(cols[i], {.pattern = Pat::Rock, .side = Side::Double}))); }
  { std::vector<vec2> h{{2.6, 0}, {2.1, 0.6}, {1.2, 1.4}, {0.3, 2.1}, {0, 2.2}}; set->add(mesh(latheGeo(h, 26), surf("#7f8aa0", {.pattern = Pat::Rock, .rough = 0.5}), {4.6, 0, -8})); set->add(bar({11, 0.8, -10.5}, {5.0, 3.5, -8.2}, 0.7, dark), bar({11, 1.2, -10.5}, {5.0, 3.9, -8.2}, 0.16, iron)); for (double u : {0.2, 0.75}) { vec3 p = mix(vec3{11, 0.8, -10.5}, vec3{5.0, 3.5, -8.2}, u); set->add(bar(p, {p.x, 0, p.z}, 0.22, iron)); } }
  std::vector<Put> st; for (int i = 0; i < 70; i++) st.push_back({{(r() - 0.5) * 24, 0.03, 4 - 14 * r()}, 0.05 + 0.16 * r(), r() * 6}); out->add(many(icoGeo(1, 1), surf("#96694a", {.pattern = Pat::Rock}), st)); out->add(bake(set)); return out;
}
}  // namespace lib
