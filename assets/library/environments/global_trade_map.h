// environment.global_trade_map: a dark hall with a huge world map on the wall, for stories about countries, trade or travel. Map 14 x 7 m, middle at (0, 3.2, -4). mapAt(lon, lat) gives the place of a city.
//   split = true: floor in two halves with a glowing gap between them (x -0.35..0.35), left half in cold light, right half in warm light. The map colours no countries and draws no borders.
#pragma once
#include "kit.h"
#include "../props/trade.h"

namespace lib {
using namespace rk;
inline const std::vector<Pts>& worldLand() {
  static const std::vector<Pts> L = {
    {{-168, 66}, {-156, 71}, {-130, 70}, {-110, 68}, {-95, 72}, {-82, 68}, {-86, 62}, {-94, 60}, {-88, 56}, {-80, 52}, {-78, 58}, {-74, 62}, {-65, 60}, {-56, 53}, {-60, 47}, {-66, 44}, {-70, 42}, {-75, 37}, {-81, 31}, {-80, 25}, {-83, 29}, {-90, 30}, {-97, 27}, {-97, 21}, {-91, 18}, {-87, 21}, {-88, 16}, {-83, 14}, {-82, 9}, {-78, 8}, {-84, 9}, {-92, 14}, {-100, 17}, {-106, 23}, {-112, 30}, {-110, 23}, {-117, 33}, {-124, 41}, {-124, 48}, {-132, 55}, {-145, 60}, {-155, 58}, {-164, 55}, {-158, 60}, {-166, 62}},
    {{-73, 78}, {-55, 82}, {-30, 83}, {-20, 76}, {-24, 70}, {-42, 60}, {-52, 65}, {-55, 72}},
    {{-78, 8}, {-72, 12}, {-62, 10}, {-50, 1}, {-35, -6}, {-39, -16}, {-48, -26}, {-57, -36}, {-65, -42}, {-68, -54}, {-74, -50}, {-72, -36}, {-70, -19}, {-80, -6}, {-79, 2}},
    {{-6, 35}, {10, 37}, {20, 32}, {32, 31}, {36, 22}, {43, 12}, {51, 11}, {42, -2}, {40, -15}, {34, -25}, {27, -34}, {18, -34}, {12, -18}, {13, -6}, {9, 3}, {-4, 5}, {-12, 8}, {-17, 14}, {-16, 24}},
    {{-9, 37}, {-9, 43}, {-1, 44}, {-4, 48}, {3, 51}, {8, 54}, {8, 57}, {12, 55}, {20, 55}, {23, 59}, {30, 60}, {22, 61}, {24, 65}, {18, 62}, {17, 57}, {12, 57}, {6, 59}, {6, 62}, {15, 68}, {26, 71}, {40, 67}, {55, 69}, {70, 73}, {85, 74}, {104, 78}, {115, 74}, {140, 73}, {160, 70}, {179, 68}, {178, 63}, {163, 60}, {162, 56}, {156, 51}, {155, 58}, {142, 59}, {135, 54}, {141, 50}, {131, 43}, {127, 39}, {129, 36}, {126, 34}, {125, 38}, {121, 39}, {118, 38}, {122, 37}, {119, 35}, {122, 31}, {119, 25}, {110, 21}, {106, 19}, {109, 12}, {105, 9}, {100, 13}, {103, 2}, {98, 8}, {97, 17}, {91, 22}, {80, 15}, {77, 8}, {73, 18}, {67, 25}, {57, 26}, {50, 30}, {56, 25}, {59, 22}, {52, 16}, {43, 13}, {35, 28}, {36, 36}, {27, 37}, {23, 38}, {19, 41}, {13, 45}, {16, 39}, {12, 43}, {8, 44}, {3, 42}, {-1, 37}},
    {{-5, 50}, {1, 51}, {0, 54}, {-3, 58}, {-6, 56}, {-3, 54}}, {{-10, 52}, {-6, 52}, {-6, 55}, {-9, 54}}, {{130, 32}, {136, 34}, {141, 36}, {142, 41}, {145, 44}, {141, 45}, {139, 38}, {132, 35}}, {{95, 5}, {106, -6}, {102, -4}}, {{109, 1}, {117, 7}, {118, 1}, {114, -4}}, {{105, -7}, {114, -8.5}, {113, -7}, {106, -6}}, {{119, 1}, {125, 1}, {121, -5}}, {{131, -1}, {141, -3}, {150, -10}, {139, -8}}, {{120, 18}, {122, 18}, {126, 7}, {122, 10}}, {{120, 23}, {122, 25}, {121, 22}}, {{80, 9}, {82, 7}, {80, 6}},
    {{114, -22}, {122, -18}, {131, -12}, {137, -12}, {136, -16}, {141, -17}, {142, -11}, {146, -19}, {153, -26}, {150, -37}, {144, -38}, {138, -35}, {131, -31}, {124, -33}, {115, -34}}, {{173, -35}, {178, -38}, {171, -44}, {167, -46}, {172, -41}}, {{44, -16}, {50, -16}, {47, -25}, {44, -22}}, {{-24, 65}, {-14, 65}, {-18, 63.5}}, {{-84, 22}, {-75, 20}, {-77, 21}}};
  return L;
}
constexpr double MAP_W = 14, MAP_H = 7, MAP_Y = 3.2, MAP_Z = -4;
inline vec3 mapAt(double lon, double lat, double out = 0.06) { return {lon / 360 * MAP_W, MAP_Y + (lat - 12) / 150 * MAP_H, MAP_Z + out}; }
inline const vec3 WASHINGTON = mapAt(-77, 39), BEIJING = mapAt(116, 40);
/** Draws the land into a canvas whose whole width is 360 degrees. */
inline void drawWorld(Canvas& c, double W, double H, Paint land, Paint edge, double w) { for (auto& l : worldLand()) { Pts p; for (auto& q : l) p.push_back({(q.x + 180) / 360 * W, H / 2 - (q.y - 12) / 150 * H}); poly(c, p); paint(c, bothInk(land, edge, w)); } }
struct TradeMap { N node; Mat gap; };
inline void tradeMapLight(World& w) { w.sun({0.15, 0.7, 0.7}); w.look.sun = {"#ffe9cc", 1.9}; w.look.amb = {"#9fb0e8", 0.55}; w.look.face.cast = "#f6efe8"; breathe(w, {.place = "room", .strength = 0.6}); w.nearShadow = {{0, 0.8, 0}, 10}; }
inline TradeMap globalTradeMap(bool split = false) {
  TradeMap q; q.node = group(); N set = group(); auto t = tex(2800, 1400, [](Canvas& c) { auto g = c.createLinearGradient(0, 0, 0, 1400); g.addColorStop(0, "#1d4a78").addColorStop(1, "#16365e"); c.fillStyle(g); c.fillRect(0, 0, 2800, 1400); c.strokeStyle("rgba(160,205,240,.16)"); c.lineWidth(3); for (int i = 1; i < 18; i++) { c.beginPath(); c.moveTo(i * 155.5, 0); c.lineTo(i * 155.5, 1400); c.stroke(); } for (int i = 1; i < 9; i++) { c.beginPath(); c.moveTo(0, i * 155.5); c.lineTo(2800, i * 155.5); c.stroke(); } drawWorld(c, 2800, 1400, "#e9d9ae", "#14243f", 9); });
  Mat frame = surf("#2a2f42", {.pattern = Pat::None}), wallM = surf("#39435f", {.pattern = Pat::Block, .w = 1.6, .h = 0.8}); set->add(box({26, 9, 0.3}, {0, 4.5, MAP_Z - 0.35}, wallM), box({MAP_W + 0.4, MAP_H + 0.4, 0.12}, {0, MAP_Y, MAP_Z - 0.1}, frame, {.r = 0.03})); q.node->add(plane(MAP_W, MAP_H, surf("#ffffff", {.pattern = Pat::None, .rough = 0.8, .map = t, .key = "worldmap"}), {0, MAP_Y, MAP_Z}));
  Mat floor = surf("#4a5573", {.pattern = Pat::Paving, .w = 1.1, .h = 1.1, .rough = 0.5}); if (!split) set->add(box({26, 0.3, 14}, {0, -0.15, 2}, floor)); else { q.gap = uniqueMat("#ff5a26", {.pattern = Pat::None, .emit = 1.6}); set->add(slab({-13, -0.6, -4.3}, {-0.35, 0, 9}, surf("#3f5688", {.pattern = Pat::Paving, .w = 1.1, .h = 1.1})), slab({0.35, -0.6, -4.3}, {13, 0, 9}, surf("#8c4650", {.pattern = Pat::Paving, .w = 1.1, .h = 1.1}))); q.node->add(box({0.7, 0.05, 13}, {0, -0.55, 2.3}, q.gap)); }
  q.node->add(bake(set)); return q;
}
/** effect.trade_route: an arc over the map from a to b with cargo running along it. flow(t): 0 = stopped and red, 1 = running and green. */
inline void tradeRoute(World& w, vec3 a, vec3 b, double bow, std::function<double(double)> flow, int beads = 7, double speed = 0.35) {
  std::vector<vec3> p; auto at = [=](double u) { return mix(a, b, u) + vec3{0, bow * 4 * u * (1 - u), 0.05 + 0.3 * std::sin(PI * u)}; }; for (int i = 0; i <= 24; i++) p.push_back(at(i / 24.0)); auto m = uniqueMat("#ff5a3a", {.pattern = Pat::None, .emit = 0.9}); auto line = mesh(tubeGeo(p, 0.022, 8), m); line->cast = false; line->dynamic = true; w.add(line); std::vector<N> cargo; const char* cols[] = {"#ffd35a", "#ffffff", "#ff9a5a"}; for (int i = 0; i < beads; i++) { auto n = box({0.2, 0.11, 0.11}, {}, surf(cols[i % 3], {.pattern = Pat::None, .emit = 0.45, .local = true}), {.r = 0.012, .cast = false}); n->dynamic = true; cargo.push_back(n); w.add(n); }
  w.tick([=](double t, World&) { const double k = clamp(flow(t)); double way = 0; const int N0 = 40; for (int i = 0; i < N0; i++) way += clamp(flow(t * (i + 0.5) / N0)) * t / N0; m->col = mix(hex("#ff4326"), hex("#3fd89a"), k); for (int i = 0; i < (int)cargo.size(); i++) { double u = std::fmod(way * speed + (i + 0.5) / cargo.size(), 1.0); cargo[i]->pos = at(u) + vec3{0, k < 0.3 ? 0.012 * std::sin(t * 40 + i * 2) : 0, 0.03}; const vec3 d = at(std::min(1.0, u + 0.01)) - at(std::max(0.0, u - 0.01)); cargo[i]->rot = quat::axis({0, 0, 1}, std::atan2(d.y, d.x)); } });
}
}  // namespace lib
