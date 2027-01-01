// TRUMP vs. XI: The Trade War That Held the World Hostage. An animated documentary; the leaders are caricatures and never speak: the narrator tells everything.
// Lengths come from trump_xi_trade_war_timing.txt (studio.py); the seconds in the keys follow the spoken words. Scenes of meetings carry the words ANIMATED RECONSTRUCTION.
#include "../../assets/library/characters/trump_2026.h"
#include "../../assets/library/characters/xi_jinping_2026.h"
#include "../../assets/library/effects/effects.h"
#include "../../assets/library/environments/chinese_government_hall.h"
#include "../../assets/library/environments/global_trade_map.h"
#include "../../assets/library/environments/global_trade_port.h"
#include "../../assets/library/environments/industrial_factory.h"
#include "../../assets/library/environments/neutral_meeting_room.h"
#include "../../assets/library/environments/rare_earth_mine.h"
#include "../../assets/library/environments/semiconductor_factory.h"
#include "../../assets/library/environments/soybean_farm.h"
using namespace rk;
using namespace lib;

namespace {
using W = std::shared_ptr<World>;
using A = std::shared_ptr<Actor>;
A put(W& w, const char* who, ActorOpt o) { auto a = w->keep(std::make_shared<Actor>(who, o)); w->add(a->node); return a; }
W room(const char* look = "office") { auto w = std::make_shared<World>(look); stateRoomLight(*w); return w; }
void reconstruction(W& w) { screenLabel(*w, {"ANIMATED RECONSTRUCTION"}, {.at = 0.055, .wide = 0.56}); }
double shake(double t, double hit, double k = 0.05) { return t < hit ? 0 : k * std::sin(47 * (t - hit)) * std::exp(-7 * (t - hit)); }

// ------------------------------------------------------------------ the hook
struct Duel { W w; TradeMap map; A trump, xi; };
Duel duel(double apart = 0.95) {
  auto w = std::make_shared<World>("office"); tradeMapLight(*w); Duel d{w, globalTradeMap(true)}; w->add(d.map.node);
  w->lamps = {{{0, 0.2, 0.6}, hex("#ff6a30"), 1.2, 4}, {{-3, 3.4, 1}, hex("#7fa6ff"), 1.8, 8}, {{3, 3.4, 1}, hex("#ff9a70"), 1.8, 8}};
  const char* cl[] = {"#3c62a8", "#5f7fb8", "#c8432f", "#e2783a"};
  for (int i = 0; i < 4; i++) { N c = shippingContainer(cl[i], i < 2 ? "ATLAS" : "ORIENT", 4); c->pos = {i < 2 ? -4.1 : 4.1, (i % 2) * 2.52, -1.9 - (i % 2) * 0.1}; w->add(c); }
  d.trump = put(w, "trump_2026", {.at = {-apart, 0, 0}, .base = 0.5}); d.xi = put(w, "xi_jinping_2026", {.at = {apart, 0, 0}, .base = -0.5}); return d;
}
W trumpHookShot() {
  Duel d = duel(); N tag = tariffTag("TARIFFS"); tag->scl = {0.6, 0.6, 0.6}; d.w->add(tag);
  d.trump->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0.5, 0}, .yaw = 0.5}).key({.t = 0.3, .dur = 0.14, .ease = "back", .yaw = 0.12, .tilt = -4}).key({.t = 0.34, .dur = 0.08, .gaze = vec2{0, 0}});
  d.trump->key({.t = 0.72, .dur = 0.14, .ease = "back", .pose = "point", .lean = 3}).key({.t = 0.75, .dur = 0.08, .face = "angry", .pop = 0.6}); d.trump->blink({9}); d.trump->live(*d.w); d.xi->live(*d.w);
  d.w->tick([tag](double t, World&) { const double f = clamp(t / 0.62), u = t - 0.62; tag->pos = {-0.76, lerp(5.2, 3.02, f * f) + (u > 0 ? 0.1 * std::sin(u * 22) * std::exp(-7 * u) : 0), -0.85}; tag->rot = euler(0, 0, 0.12 * std::sin(t * 6)); });
  auto path = cameraPath({{.t = 0, .p = {-0.5, 1.58, 2.35}, .look = vec3{-0.82, 1.56, 0}, .fov = 64}, {.t = 0.5, .p = {-0.62, 1.56, 1.75}, .look = vec3{-0.76, 1.62, 0}, .fov = 66, .move = 0.45, .creep = 0.18, .ease = "out"}});
  d.w->camera = [path](double t, Camera& c) { path(t, c); c.pos.y += shake(t, 0.62); }; return d.w;
}
W xiHookShot() {
  Duel d = duel(); N stand = box({0.62, 0.95, 0.62}, {1.62, 0.475, 0.25}, flatMat("#2b3040"), {.r = 0.02}), ore = rareEarths(true, 4);
  ore->pos = {1.6, 0.95, 0.25}; ore->scl = {0.85, 0.85, 0.85}; ore->rot = euler(0, -0.25, 0); d.w->add(stand); d.w->add(ore); auto star = d.w->keep(std::make_shared<Star>(8, false)); d.w->add(star->node);
  d.xi->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.6, 0}, .yaw = -0.5}).key({.t = 0.2, .dur = 0.14, .ease = "back", .yaw = -0.05, .tilt = 3}).key({.t = 0.24, .dur = 0.08, .gaze = vec2{0, 0}}).key({.t = 0.58, .dur = 0.18, .face = "smug", .gripR = vec3{1.45, 1.36, 0.3}});
  d.xi->blink({9}); d.xi->live(*d.w); d.trump->live(*d.w);
  d.w->lateTick([star](double t, World& q) { star->show(std::max(0.0, std::sin(PI * clamp((t - 0.7) / 0.45))), {1.75, 1.45, 0.4}, 0.9, q, t); });
  d.w->camera = cameraPath({{.t = 0, .p = {0.85, 1.56, 2.35}, .look = vec3{1.12, 1.48, 0}, .fov = 64}, {.t = 0.45, .p = {1.1, 1.54, 1.95}, .look = vec3{1.28, 1.4, 0}, .fov = 64, .move = 0.42, .creep = 0.18, .ease = "out"}}); return d.w;
}
W faceoffShot() {
  Duel d = duel(0.82);
  d.trump->key({.t = 0, .dur = 0, .face = "stern", .pose = "hipsHands", .gaze = vec2{0.9, 0}, .yaw = 0.75}).key({.t = 0.3, .dur = 0.18, .ease = "back", .lean = 7}).key({.t = 1.55, .dur = 0.14, .face = "angry", .lean = 11, .shake = 0.7});
  d.xi->key({.t = 0, .dur = 0, .face = "stern", .pose = "hipsHands", .gaze = vec2{-0.9, 0}, .yaw = -0.75}).key({.t = 0.42, .dur = 0.18, .ease = "back", .lean = -7}).key({.t = 1.6, .dur = 0.14, .eyes = "tense", .lean = -11, .shake = 0.7});
  for (auto& a : {d.trump, d.xi}) { a->blink({9}); a->live(*d.w); }
  d.w->tick([g = d.map.gap](double t, World& q) { g->s.emit = 1.5 + 0.7 * std::sin(t * 9); q.lamps[0].k = 1.2 + 0.4 * std::sin(t * 9); });
  d.w->camera = cameraPath({{.t = 0, .p = {0, 1.7, 3.55}, .look = vec3{0, 1.4, -0.2}, .fov = 70, .creep = 0.2}, {.t = 1.95, .p = {0, 1.5, 2.75}, .look = vec3{0, 1.32, 0}, .fov = 68, .move = 0.55, .creep = 0.12, .ease = "soft"}}); return d.w;
}

// ------------------------------------------------------------------ blow and answer
W officeShot() {
  auto w = room(); w->add(presidentialOffice()); auto a = put(w, "trump_2026", {.at = {0, 0, -1.85}}); N p = paperStack("TARIFFS", "SIGNED", 18); w->add(p); const double HIT = 2.55;
  auto y = [HIT](double t) { return 0.845 + 0.34 * smoothstep(1.5, 2.1, t) * (1 - std::pow(clamp((t - 2.38) / (HIT - 2.38)), 2)); };
  a->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0, 0.8}, .pitch = 0.2});
  for (int i = 0; i <= 66; i++) { double t = i * 0.05; a->key({.t = t, .dur = 0.05, .ease = "linear", .settle = 0, .gripL = vec3{-0.23, y(t) + 0.08, -1.08}, .gripR = vec3{0.23, y(t) + 0.08, -1.08}}); }
  a->key({.t = 1.2, .dur = 0.12, .gaze = vec2{0, 0}, .pitch = 0}).key({.t = 1.7, .dur = 0.12, .face = "suspicious", .tilt = 5}).key({.t = HIT, .dur = 0.06, .face = "angry", .tilt = 0, .pop = 1}).key({.t = HIT + 0.45, .dur = 0.14, .face = "stern"}); a->blink({1.17}); a->live(*w);
  w->tick([p, y](double t, World&) { p->pos = {0, y(t), -1.12}; });
  puffs(*w, {.from = {0, 0.9, -0.95}, .v = {0, 0.35, 0.5}, .spread = 0.8, .start = HIT, .every = 0.006, .life = 0.7, .size = 0.2, .count = 18, .col = "#fff6e4", .gravity = 0, .solid = 0.5});
  screenLabel(*w, {"2025"}, {.at = 0.1, .wide = 0.5, .from = 0.15, .pop = true});
  auto path = cameraPath({{.t = 0, .p = {0.75, 1.65, 2.1}, .look = vec3{0, 1.45, -1.7}, .fov = 68, .creep = 0.22}, {.t = 2.5, .p = {0.3, 1.5, 0.85}, .look = vec3{0, 1.28, -1.7}, .fov = 68, .move = 0.6, .creep = 0.1, .ease = "soft"}});
  w->camera = [path, HIT](double t, Camera& c) { path(t, c); c.pos.y += shake(t, HIT, 0.04); }; return w;
}
W tariffShot() {
  auto w = std::make_shared<World>("cityDay"); portLight(*w); w->add(globalTradePort().node); N c = shippingContainer("#c8432f", "MADE IN CHINA", 4.4), tag = tariffTag(); c->pos = {0, 0, -2.6}; w->add(c); w->add(tag); const double HIT = 0.78;
  w->tick([=](double t, World&) {
    const double f = clamp((t - 0.35) / (HIT - 0.35)), u = t - HIT; tag->pos = {0, lerp(9.0, 3.3, f * f) + (u > 0 ? 0.16 * std::sin(u * 18) * std::exp(-5 * u) : 0), -1.2}; tag->rot = euler(0, 0, u > 0 ? 0.13 * std::sin(u * 7) * std::exp(-1.2 * u) : 0.05);
    const double sq = u > 0 ? 0.13 * std::exp(-7 * u) * std::cos(20 * u) : 0; c->scl = {1 + sq * 0.5, 1 - sq, 1}; });
  puffs(*w, {.from = {0, 0.15, -1.3}, .v = {0, 0.45, 0.1}, .spread = 1.7, .start = HIT, .every = 0.008, .life = 0.9, .size = 0.4, .count = 30, .col = "#e9dcc6", .gravity = 0, .solid = 0.6});
  auto path = cameraPath({{.t = 0, .p = {1.2, 1.5, 4.0}, .look = vec3{0, 1.65, -2}, .fov = 70, .creep = 0.3}, {.t = 2.2, .p = {-0.5, 1.4, 3.6}, .look = vec3{0, 1.6, -2}, .fov = 70, .move = 1.1, .creep = 0.1, .ease = "soft"}});
  w->camera = [path, HIT](double t, Camera& q) { path(t, q); q.pos.y += shake(t, HIT, 0.09); }; return w;
}
W hallShot() {
  auto w = room(); w->add(chineseGovernmentHall()); auto a = put(w, "xi_jinping_2026", {.at = {0, 0.1, -1.72}});
  a->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.4, 0}, .yaw = 0.35}).key({.t = 0.45, .dur = 0.14, .ease = "back", .face = "stern", .gaze = vec2{0, 0}, .yaw = 0}).key({.t = 0.95, .dur = 0.2, .ease = "back", .pose = "wave", .tilt = 3}).key({.t = 1.6, .dur = 0.16, .pose = "point", .yaw = 0.2, .tilt = -3});
  a->blink({0.42, 1.5}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-0.8, 1.35, 3.0}, .look = vec3{0, 1.85, -1.8}, .fov = 70, .creep = 0.15}, {.t = 1.5, .p = {-0.35, 1.5, 1.1}, .look = vec3{0, 1.45, -1.7}, .fov = 68, .move = 1.2, .creep = 0.14, .ease = "soft"}}); return w;
}
W mineralsShot() {
  auto w = std::make_shared<World>("cityDay"); mineLight(*w); w->add(rareEarthMine()); auto gate = std::make_shared<Barrier>(boomBarrier({"LICENSE", "REQUIRED"})); w->keep(gate); gate->node->pos = {-1.15, 0, 0.3}; w->add(gate->node);
  N van = trafficCar("van", "#e6e2d6"); van->pos = {1.6, 0, -2.6}; van->rot = euler(0, PI * 0.9, 0); w->add(van);
  for (int i = 0; i < 4; i++) { N o = rareEarths(true, 3 + i); o->pos = {i == 3 ? -0.2 : -0.75 + i * 1.02, i == 3 ? 0.47 : 0, i == 3 ? -0.8 : -0.75}; w->add(o); }
  w->tick([gate](double t, World&) { double u = t - 0.85; gate->lift(1.25 * (1 - ease(clamp((t - 0.25) / 0.6), "in")) + (u > 0 ? 0.07 * std::fabs(std::sin(u * 13)) * std::exp(-5 * u) : 0)); });
  puffs(*w, {.from = {5, 3.2, -8}, .v = {0, 0.4, 0}, .spread = 1.6, .every = 0.05, .life = 1.6, .size = 1.0, .count = 26, .col = "#d8b48c", .gravity = -0.4, .solid = 0.35});
  w->camera = cameraPath({{.t = 0, .p = {1.35, 1.95, 4.2}, .look = vec3{-0.1, 1.45, -1}, .fov = 72, .creep = 0.2}, {.t = 1.8, .p = {0.3, 1.65, 3.75}, .look = vec3{-0.15, 1.3, -0.8}, .fov = 68, .move = 0.9, .creep = 0.1, .ease = "soft"}}); return w;
}
W usesShot() {
  auto w = room(); auto f = std::make_shared<Factory>(industrialFactory()); w->keep(f); w->add(f->node); auto c = w->keep(car({.type = "coupe", .col = "#d8432e", .cabin = false}));
  N phone = smartphone(), chip = microchip("AI"), chipUp = group({chip}), ore = rareEarths(true, 5); chip->rot = euler(PI / 2 - 0.25, 0, 0); ore->scl = {0.8, 0.8, 0.8}; w->add(c->node); w->add(phone); w->add(chipUp); w->add(ore);
  auto pop = [](double u) { return u <= 0 ? 0.001 : u < 0.1 ? u / 0.1 * 1.18 : 1 + 0.18 * std::exp(-12 * (u - 0.1)) * std::cos(26 * (u - 0.1)); };
  w->tick([=](double t, World&) {
    f->run(0.42 * t); f->swing(t); ore->pos = Factory::onBelt(-1.15 - 0.12 * t); const double T[] = {0.5, 1.3, 2.4};
    for (int i = 0; i < 3; i++) { const double k = pop(t - T[i]), x = -0.72 + i * 0.72 + 0.03 * t;
      if (i == 0) { c->put(x, 0.955, -0.42, -0.5); c->node->scl = vec3{1, 1, 1} * (0.19 * k); }
      else if (i == 1) { phone->pos = {x - 0.05, 0.955, -0.45}; phone->scl = vec3{1, 1, 1} * (0.86 * k); phone->rot = euler(-0.08, 0.2, 0); }
      else { chipUp->pos = {x, 1.22, -0.45}; chipUp->scl = vec3{1, 1, 1} * (0.5 * k); chipUp->rot = euler(0, -0.25 + 0.1 * std::sin(t * 3), 0); } } });
  w->nearShadow = {{0, 1, -0.5}, 7};
  w->camera = cameraPath({{.t = 0, .p = {-0.75, 1.65, 1.6}, .look = vec3{-0.55, 1.2, -0.5}, .fov = 64, .creep = 0.05}, {.t = 1.5, .p = {-0.05, 1.62, 1.75}, .look = vec3{-0.05, 1.22, -0.5}, .fov = 64, .move = 0.7, .creep = 0.05, .ease = "soft"}, {.t = 2.6, .p = {0.3, 1.62, 2.05}, .look = vec3{0.2, 1.2, -0.5}, .fov = 66, .move = 0.6, .creep = 0.12, .ease = "soft"}}); return w;
}

// ------------------------------------------------------------------ the crossfire
void routes(World& w, std::function<double(double)> flow) {
  const vec3 rotterdam = mapAt(4, 51), lagos = mapAt(4, 7), santos = mapAt(-47, -24), sydney = mapAt(150, -33), dubai = mapAt(55, 25), shanghai = mapAt(121, 31);
  tradeRoute(w, WASHINGTON, rotterdam, 0.7, flow, 5); tradeRoute(w, shanghai, rotterdam, 1.1, flow, 7, 0.3); tradeRoute(w, WASHINGTON, santos, -0.3, flow, 4); tradeRoute(w, shanghai, sydney, 0.35, flow, 4); tradeRoute(w, dubai, lagos, -0.25, flow, 4); tradeRoute(w, santos, lagos, 0.4, flow, 4);
  for (vec3 p : {WASHINGTON, BEIJING}) {
    for (int i = 0; i < 2; i++) {
      auto m = uniqueMat("#ff4a26", {.pattern = Pat::None, .emit = 1.0, .side = Side::Double, .blend = Blend::Alpha, .depthWrite = false}); auto n = mesh(ringGeo(0.86, 1, 48), m, p); n->cast = false; n->order = 3; n->dynamic = true; w.add(n);
      w.tick([=](double t, World&) { const double u = std::fmod(t * 0.8 + i * 0.5, 1.0), k = 1 - clamp(flow(t)), s = 0.08 + 1.5 * u * (0.3 + 0.7 * k); n->scl = {s, s, 1}; m->s.opacity = (1 - u) * (0.35 + 0.6 * k); m->col = mix(hex("#3fd89a"), hex("#ff4a26"), k); });
    }
    auto n = mesh(sphereGeo(0.09, 18, 12), surf("#fff2c0", {.pattern = Pat::None, .emit = 1.4}), p); n->cast = false; w.add(n);
  }
}
W mapShot() {
  auto w = std::make_shared<World>("office"); tradeMapLight(*w); w->add(globalTradeMap().node); routes(*w, [](double t) { return 0.65 - 0.15 * smoothstep(0.7, 1.3, t); });
  w->camera = cameraPath({{.t = 0, .p = {-2.6, 4.0, -0.7}, .look = vec3{-2.4, 4.0, -4}, .fov = 66, .creep = 0.2}, {.t = 1.6, .p = {0.4, 3.9, 0.4}, .look = vec3{0.4, 3.75, -4}, .fov = 72, .move = 1.2, .creep = -0.1, .ease = "soft"}, {.t = 2.9, .p = {3.2, 3.8, -0.1}, .look = vec3{3.3, 3.6, -4}, .fov = 72, .move = 0.95, .creep = 0.1, .ease = "soft"}}); return w;
}
W factoryShot() {
  auto w = room(); auto f = std::make_shared<Factory>(industrialFactory()); w->keep(f); w->add(f->node); auto a = put(w, "leo", {.at = {0.2, 0, -1.65}});
  a->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed", .gaze = vec2{-0.6, 0.4}}).key({.t = 0.14, .dur = 0.14, .ease = "back", .face = "nervous", .pose = "shrug", .gaze = vec2{0, 0}, .sweat = 1}); a->live(*w);
  for (int i = 0; i < 4; i++) if (i != 2) w->add(box({0.5, 0.4, 0.45}, Factory::onBelt(-1.5 + i * 0.95) + vec3{0, 0.2, 0}, flatMat(i % 2 ? "#c99a5c" : "#b98548"), {.r = 0.02}));
  w->tick([f](double t, World& q) { double k = std::fmod(t * 4, 1.0) < 0.5 ? 1 : 0.1; f->lamp->s.emit = 3 * k; q.lamps = {{{0.2, 3.3, -3.4}, hex("#ff3a24"), 3.0 * k + 0.01, 6}}; });
  w->camera = cameraPath({{.t = 0, .p = {0.55, 1.6, 1.5}, .look = vec3{0.15, 1.38, -1.6}, .fov = 68, .creep = 0.5}}); return w;
}
W farmShot() {
  auto w = std::make_shared<World>("country"); farmLight(*w); w->add(soybeanFarm()); auto a = put(w, "max", {.at = {0.15, 0, -0.3}});
  a->key({.t = 0, .dur = 0, .face = "sad", .pose = "relaxed", .gaze = vec2{-0.7, 0.5}, .yaw = -0.3}).key({.t = 0.16, .dur = 0.14, .ease = "back", .face = "nervous", .gaze = vec2{0, 0}, .yaw = 0.05, .pop = 0.5}).key({.t = 0.2, .dur = 0.2, .pose = "slump"}); a->live(*w);
  for (int i = 0; i < 3; i++) { N s = soybeanSack(); s->pos = {-0.75 + (i == 2 ? 1.75 : i * 0.05), 0, 0.1 - (i == 1 ? 0.75 : 0)}; s->scl = {1.1, 1.1, 1.1}; w->add(s); }
  w->camera = cameraPath({{.t = 0, .p = {0.45, 1.55, 2.9}, .look = vec3{-0.05, 1.22, -0.5}, .fov = 70, .creep = 0.5}}); return w;
}
W portShot() {
  auto w = std::make_shared<World>("cityDay"); portLight(*w); w->add(globalTradePort().node); auto gate = std::make_shared<Barrier>(boomBarrier()); w->keep(gate); gate->node->pos = {-1.7, 0, 0.4}; w->add(gate->node);
  const char* hull[] = {"#27508a", "#a8412f", "#2f7f6a", "#6a4a86"}; std::vector<N> ships; for (int i = 0; i < 4; i++) { N s = cargoShip(hull[i], i + 2); s->dynamic = true; ships.push_back(s); w->add(s); }
  N c = shippingContainer("#e2a63a", "ATLAS", 4.2); w->add(c); c->add(bar({0, 2.5, 0}, {0, 9, 0}, 0.06, flatMat("#30384a")));
  w->tick([=](double t, World&) {
    for (int i = 0; i < 4; i++) { const double go = 1.5 * (1 - std::exp(-1.6 * t)); ships[i]->pos = {-3.0 + (i % 2 ? 5.0 : 0) + go * (i % 2 ? -1 : 1), -0.75 + 0.07 * std::sin(t * 1.7 + i), -13.0 - i * 9}; ships[i]->rot = quat::axis({0, 1, 0}, i % 2 ? PI + 0.12 : 0.1) * quat::axis({1, 0, 0}, 0.018 * std::sin(t * 1.9 + i)); }
    c->pos = {-0.6 + 0.12 * std::sin(t * 2.4), 4.7, -3.8}; c->rot = quat::axis({0, 0, 1}, 0.05 * std::sin(t * 2.4 + 0.6)); gate->lift(1.2 * (1 - ease(clamp((t - 0.75) / 0.5), "in"))); });
  puffs(*w, {.from = {-9.6, 5.2, -13}, .v = {0.3, 0.8, 0}, .spread = 0.8, .every = 0.09, .life = 2.2, .size = 0.9, .count = 30, .col = "#8f97a6", .gravity = 0.3, .solid = 0.5});
  w->camera = cameraPath({{.t = 0, .p = {0.8, 1.7, 5.4}, .look = vec3{-0.1, 2.2, -8}, .fov = 72, .creep = 0.2}, {.t = 2.5, .p = {-0.3, 4.6, 4.6}, .look = vec3{0.1, 1.6, -12}, .fov = 72, .move = 1.9, .creep = 0.1, .ease = "soft"}}); return w;
}

// ------------------------------------------------------------------ the talks
struct Table { W w; A trump, xi; };
Table table() { auto w = room(); w->add(neutralMeetingRoom()); reconstruction(w); return {w, put(w, "trump_2026", sitAt(-0.72, 0.3)), put(w, "xi_jinping_2026", sitAt(0.72, -0.3))}; }
void live(Table& s) { s.trump->live(*s.w); s.xi->live(*s.w); }
W meetingShot() {
  Table s = table(); s.trump->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0.8, 0}, .yaw = 0.5}).key({.t = 0.85, .dur = 0.16, .face = "deadpan", .tilt = -4});
  s.xi->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.8, 0}, .yaw = -0.5}).key({.t = 1.0, .dur = 0.16, .pitch = 0.12}); s.trump->blink({0.5}); s.xi->blink({0.8}); live(s);
  s.w->camera = cameraPath({{.t = 0, .p = {0.9, 2.1, 4.1}, .look = vec3{0, 1.35, -1}, .fov = 70, .creep = 0.4}}); return s.w;
}
W pausesShot() {
  Table s = table(); s.trump->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.6, 0}, .yaw = 0.35}).key({.t = 0.15, .dur = 0.18, .ease = "back", .pose = "point", .tilt = 4}).key({.t = 1.5, .dur = 0.16, .face = "deadpan", .pose = "relaxed"});
  s.xi->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.7, 0}, .yaw = -0.35}).key({.t = 0.95, .dur = 0.18, .ease = "back", .face = "suspicious", .pose = "shrug", .tilt = -4}).key({.t = 1.6, .dur = 0.16, .face = "deadpan", .pose = "relaxed"}); s.trump->blink({1.47}); s.xi->blink({0.9}); live(s);
  N p = tradeAgreement("PAUSE", "PROPOSAL"); p->pos = {0, 0.79, -0.3}; p->rot = euler(-PI / 2, 0, 0); s.w->add(p);
  s.w->camera = cameraPath({{.t = 0, .p = {-0.45, 1.42, 0.95}, .look = vec3{-0.66, 1.2, -1.15}, .fov = 64, .creep = 0.1}, {.t = 1.0, .p = {0.45, 1.42, 0.95}, .look = vec3{0.66, 1.16, -1.15}, .fov = 64, .move = 0.42, .creep = 0.1, .ease = "soft"}, {.t = 2.0, .p = {0, 1.7, 2.1}, .look = vec3{0, 1.05, -0.9}, .fov = 68, .move = 0.55, .creep = 0.08, .ease = "soft"}}); return s.w;
}
W channelsShot() {
  auto w = std::make_shared<World>("office"); tradeMapLight(*w); w->add(globalTradeMap().node); routes(*w, [](double t) { return smoothstep(0.35, 0.7, t); });
  w->camera = cameraPath({{.t = 0, .p = {1.2, 3.9, 0.3}, .look = vec3{1.3, 3.75, -4}, .fov = 72, .creep = 0.5}}); return w;
}
W damageShot() {
  Table s = table(); N p = tradeAgreement("PAUSE", "PROPOSAL"); s.w->add(p);
  s.w->tick([p](double t, World&) { const double k = ease(clamp((t - 0.3) / 0.6), "soft"); p->pos = {lerp(-0.45, 0, k), 0.79, -0.3}; p->rot = euler(-PI / 2, 0, 0) * quat::axis({0, 0, 1}, 0.3 * (1 - k)); });
  s.trump->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.4, 0.8}, .yaw = 0.3, .gripR = vec3{-0.4, 0.86, -0.3}}).key({.t = 0.3, .dur = 0.6, .gripR = vec3{-0.12, 0.86, -0.32}}).key({.t = 1.5, .dur = 0.14, .face = "nervous", .gaze = vec2{0.8, 0}});
  s.xi->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{-0.5, 0.8}, .yaw = -0.3}).key({.t = 0.9, .dur = 0.25, .gripL = vec3{0.2, 0.86, -0.32}}).key({.t = 1.35, .dur = 0.14, .face = "relieved", .pitch = 0.15}); s.trump->blink({1.0}); s.xi->blink({0.6}); live(s);
  s.w->camera = cameraPath({{.t = 0, .p = {-0.3, 1.9, 2.1}, .look = vec3{0, 1.02, -0.8}, .fov = 68, .creep = 0.2}}); return s.w;
}

// ------------------------------------------------------------------ the pause
W truceShot() {
  Table s = table(); N p = tradeAgreement(); p->pos = {0, 1.215, -0.42}; p->rot = euler(-0.1, 0, 0); p->scl = {0.92, 0.92, 0.92}; s.w->add(p); s.w->add(box({0.4, 0.05, 0.2}, {0, 0.8, -0.44}, flatMat("#33363f")));
  s.trump->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0, 0}, .yaw = 0.15}).key({.t = 1.5, .dur = 0.16, .ease = "back", .face = "smug", .pose = "wave", .tilt = -4}).key({.t = 2.6, .dur = 0.2, .face = "content", .pose = "relaxed", .yaw = 0.4});
  s.xi->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = -0.15}).key({.t = 1.7, .dur = 0.16, .face = "content", .pitch = 0.18}).key({.t = 2.1, .dur = 0.2, .pitch = 0}).key({.t = 2.8, .dur = 0.2, .face = "deadpan", .yaw = -0.4}); s.trump->blink({0.9}); s.xi->blink({1.2}); live(s);
  s.w->tick([](double t, World& q) { double k = 0; for (double f : {0.55, 1.9, 2.35}) k = std::max(k, flashAt(t, f)); q.flash = 0.28 * k; q.lamps = {{{0.4, 2.0, 2.4}, {0.9, 0.95, 1}, 4 * k + 0.01, 8}}; });
  s.w->camera = cameraPath({{.t = 0, .p = {0.1, 1.55, 2.9}, .look = vec3{0, 1.35, -1}, .fov = 70, .creep = 0.12}, {.t = 2.6, .p = {0, 1.42, 1.65}, .look = vec3{0, 1.22, -0.8}, .fov = 68, .move = 1.1, .creep = 0.1, .ease = "soft"}}); return s.w;
}
W calendarShot() {
  auto w = std::make_shared<World>("office"); tradeMapLight(*w); w->add(globalTradeMap().node); auto c = std::make_shared<Calendar>(wallCalendar(2026, 12, 8, 10)); w->keep(c); c->node->pos = {0, 1.85, -0.6}; w->add(c->node); w->add(box({0.1, 1.0, 0.1}, {0, 0.45, -0.72}, flatMat("#33363f")));
  N a = usFlag(1), b = chinaFlag(-1); a->pos = {-1.75, 0, -1.3}; b->pos = {1.75, 0, -1.3}; w->add(a); w->add(b);
  w->tick([c](double t, World&) { for (int k = 0; k < 7; k++) c->page(k, 2.6 * ease(clamp((t - 0.06 - k * 0.095) / 0.24), "in")); });
  w->camera = cameraPath({{.t = 0, .p = {0.35, 1.9, 1.95}, .look = vec3{0, 1.72, -0.6}, .fov = 68, .creep = 0.1}, {.t = 1.15, .p = {0.32, 1.85, 1.3}, .look = vec3{0.22, 1.66, -0.6}, .fov = 68, .move = 0.5, .creep = 0.08, .ease = "soft"}}); return w;
}
W notpeaceShot() {
  Table s = table(); N p = paperStack("TRUCE", "6 MONTHS", 3); p->pos = {0, 0.79, -0.32}; s.w->add(p);
  s.trump->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.5, 0.7}, .yaw = 0.3}).key({.t = 1.75, .dur = 0.08, .face = "suspicious", .gaze = vec2{0.95, 0}}).key({.t = 1.85, .dur = 0.16, .ease = "back", .yaw = 0.6, .tilt = 4});
  s.xi->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{-0.5, 0.7}, .yaw = -0.3}).key({.t = 2.1, .dur = 0.08, .face = "suspicious", .gaze = vec2{-0.95, 0}}).key({.t = 2.2, .dur = 0.16, .ease = "back", .yaw = -0.6, .tilt = -4}); s.trump->blink({1.7}); s.xi->blink({2.05}); live(s);
  s.w->camera = cameraPath({{.t = 0, .p = {0.08, 1.75, 0.22}, .look = vec3{0, 0.8, -0.36}, .fov = 60, .creep = 0.08}, {.t = 1.75, .p = {0, 1.55, 2.0}, .look = vec3{0, 1.12, -0.9}, .fov = 68, .move = 0.8, .creep = 0.12, .ease = "soft"}}); return s.w;
}
/** Only for this film: a glass dome with a padlock that comes down over the chip. */
N controlDome() {
  auto g = group(); Mat glass = surf("#bfe6f4", {.pattern = Pat::None, .rough = 0.08, .side = Side::Double, .local = true, .env = 0.35, .opacity = 0.32, .blend = Blend::Alpha, .depthWrite = false});
  auto d = mesh(sphereGeo(0.5, 36, 18, 0, 2 * PI, 0, PI / 2), glass); d->scl = {1, 1.25, 1}; d->cast = false; d->order = 6; g->add(d); g->add(mesh(torusGeo(0.5, 0.035, 12, 48), steel("#8c94a4"), {0, 0.02, 0}, euler(PI / 2, 0, 0)));
  g->add(box({0.22, 0.18, 0.09}, {0, 0.1, 0.55}, flatMat("#e0a030", 0.5), {.r = 0.025}), mesh(torusGeo(0.07, 0.02, 10, 24, PI), steel(), {0, 0.19, 0.55}), mesh(sphereGeo(0.024, 12, 8), flatMat("#33262a"), {0, 0.11, 0.6})); return g;
}
W chipsShot() {
  auto w = room(); w->add(semiconductorFactory()); N chip = microchip("AI"), up = group({chip}), dome = controlDome(), disc = wafer(); chip->rot = euler(PI / 2 - 0.35, 0, 0); up->scl = {0.62, 0.62, 0.62}; w->add(up); w->add(dome); w->add(disc); const double HIT = 2.72;
  auto a = put(w, "trump_2026", {.at = {-1.0, 0, -1.0}, .base = 0.45}), b = put(w, "xi_jinping_2026", {.at = {1.0, 0, -1.0}, .base = -0.45});
  a->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.8, 0.4}, .yaw = 0.4}).key({.t = 0.8, .dur = 0.18, .ease = "back", .pose = "point"}).key({.t = 1.6, .dur = 0.16, .face = "stern", .pose = "hipsHands"}).key({.t = HIT + 0.05, .dur = 0.08, .face = "surprised", .pop = 0.7}).key({.t = HIT + 0.55, .dur = 0.14, .face = "stern", .gaze = vec2{0.9, 0}});
  b->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.8, 0.4}, .yaw = -0.4}).key({.t = 1.2, .dur = 0.18, .ease = "back", .face = "suspicious", .pose = "think"}).key({.t = HIT + 0.08, .dur = 0.08, .face = "surprised", .pop = 0.5}).key({.t = HIT + 0.6, .dur = 0.14, .face = "stern", .gaze = vec2{-0.9, 0}}); a->blink({1.0}); b->blink({1.15}); a->live(*w); b->live(*w);
  w->tick([=](double t, World&) {
    up->pos = {0, 1.28 + 0.025 * std::sin(t * 2.5), -0.6}; up->rot = euler(0, 0.5 * std::sin(t * 1.3), 0); const double f = clamp((t - 2.35) / (HIT - 2.35)), u = t - HIT; dome->pos = {0, lerp(6.5, 0.9, f * f) + (u > 0 ? 0.05 * std::fabs(std::sin(u * 14)) * std::exp(-6 * u) : 0), -0.6};
    disc->pos = {0, 2.55, -2.2}; disc->rot = euler(0, 0.35 * std::sin(t), t * 0.5); disc->scl = {1.25, 1.25, 1.25}; dome->scl = {1.32, 1.32, 1.32}; });
  auto path = cameraPath({{.t = 0, .p = {0.25, 1.65, 1.35}, .look = vec3{0, 1.42, -0.6}, .fov = 66, .creep = -0.1}, {.t = 1.7, .p = {0, 1.62, 2.75}, .look = vec3{0, 1.4, -0.8}, .fov = 70, .move = 1.1, .creep = 0.14, .ease = "soft"}});
  w->camera = [path, HIT](double t, Camera& c) { path(t, c); c.pos.y += shake(t, HIT, 0.03); }; return w;
}
W stepbackShot() {
  Duel d = duel(0.78);
  d.trump->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0.9, 0.2}, .yaw = 0.7, .lean = 8}).key({.t = 0.95, .dur = 0.1, .face = "nervous", .gaze = vec2{0.6, 0.9}}).key({.t = 1.4, .dur = 0.85, .ease = "linear", .lean = 0, .at = vec3{-1.22, 0, 0}, .walk = 1}).key({.t = 2.3, .dur = 0.14, .face = "relieved", .gaze = vec2{0.6, 0}, .yaw = 0.5});
  d.xi->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{-0.9, 0.2}, .yaw = -0.7, .lean = -8}).key({.t = 1.05, .dur = 0.1, .face = "nervous", .gaze = vec2{-0.6, 0.9}}).key({.t = 1.5, .dur = 0.85, .ease = "linear", .lean = 0, .at = vec3{1.22, 0, 0}, .walk = 1}).key({.t = 2.4, .dur = 0.14, .face = "relieved", .gaze = vec2{-0.6, 0}, .yaw = -0.5});
  d.trump->blink({0.92}); d.xi->blink({1.02}); d.trump->live(*d.w); d.xi->live(*d.w);
  d.w->tick([g = d.map.gap](double t, World& q) { const double k = 1 - 0.6 * smoothstep(1.4, 2.4, t); g->s.emit = k * (1.5 + 0.5 * std::sin(t * 8)); q.lamps[0].k = 1.3 * k; });
  d.w->camera = cameraPath({{.t = 0, .p = {0, 1.55, 2.8}, .look = vec3{0, 1.28, 0}, .fov = 68, .creep = 0.1}, {.t = 2.2, .p = {0, 1.9, 4.6}, .look = vec3{0, 1.2, -0.4}, .fov = 70, .move = 1.1, .creep = -0.1, .ease = "soft"}}); return d.w;
}
W pauseShot() {
  Duel d = duel(1.22); routes(*d.w, [](double) { return 0.55; });
  d.trump->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0, 0}, .yaw = 0.2}).key({.t = 1.9, .dur = 0.08, .face = "suspicious", .gaze = vec2{0.95, 0}}).key({.t = 2.05, .dur = 0.2, .ease = "back", .yaw = 0.55}).key({.t = 3.4, .dur = 0.18, .pose = "hipsHands", .tilt = 3});
  d.xi->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = -0.2}).key({.t = 2.2, .dur = 0.08, .face = "suspicious", .gaze = vec2{-0.95, 0}}).key({.t = 2.35, .dur = 0.2, .ease = "back", .yaw = -0.55}).key({.t = 3.7, .dur = 0.18, .pose = "hipsHands", .tilt = -3});
  d.trump->blink({0.8, 1.87}); d.xi->blink({1.1, 2.17}); d.trump->live(*d.w); d.xi->live(*d.w);
  d.w->tick([g = d.map.gap](double t, World& q) { g->s.emit = 0.6 + 0.25 * std::sin(t * 3); q.lamps[0].k = 0.5; });
  screenLabel(*d.w, {"A PAUSE,", "NOT A SOLUTION"}, {.at = 0.14, .wide = 0.9, .from = 2.42, .col = "#ffb800", .box = "", .font = "Anton-Regular", .pop = true});
  d.w->camera = cameraPath({{.t = 0, .p = {0, 1.75, 4.2}, .look = vec3{0, 1.45, -0.5}, .fov = 70, .creep = -0.16}}); return d.w;
}
}  // namespace

RK_SCENE(trump_xi_trade_war) {
  Film f = joinShots({{"trump_hook", 1.4, trumpHookShot}, {"xi_hook", 1.4, xiHookShot}, {"faceoff", 2.6, faceoffShot}, {"leverage", 3.8, faceoffShot}, {"terms_of_trade", 3.8, mapShot}, {"office", 3.3, officeShot}, {"tariff", 2.6, tariffShot}, {"routes", 3.8, tariffShot}, {"chain", 3.8, portShot}, {"hall", 2.2, hallShot}, {"minerals", 1.9, mineralsShot}, {"uses", 3.4, usesShot}, {"controls", 3.8, mineralsShot}, {"materials", 3.8, usesShot}, {"map", 3.2, mapShot}, {"factory", 0.6, factoryShot}, {"farm", 0.7, farmShot}, {"port", 2.9, portShot}, {"different_links", 3.8, factoryShot}, {"exposure", 3.8, farmShot}, {"meeting", 1.5, meetingShot}, {"pauses", 2.4, pausesShot}, {"channels", 1.2, channelsShot}, {"damage", 2.3, damageShot}, {"channels_open", 3.8, channelsShot}, {"pause_not_settlement", 3.8, pausesShot}, {"truce", 3.7, truceShot}, {"calendar", 1.9, calendarShot}, {"commitments", 3.8, truceShot}, {"six_months", 3.8, calendarShot}, {"notpeace", 3.0, notpeaceShot}, {"chips", 3.9, chipsShot}, {"chips_equipment", 3.8, chipsShot}, {"technology_questions", 3.8, notpeaceShot}, {"stepback", 2.7, stepbackShot}, {"deadline", 3.8, calendarShot}, {"disputes_wait", 3.8, pauseShot}, {"pause", 5.0, pauseShot}});
  f.captions = {
#include "captions.inc"
  };
  return f;
}
