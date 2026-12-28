// The Burglar Who Fixed Everything. Somebody breaks into Gus's bakery every night and repairs things.
// Lengths come from night_baker_timing.txt (written by studio.py from the spoken words); the seconds in the keys follow those words.
#include "../../assets/library/characters/doctor_fern.h"
#include "../../assets/library/characters/gus_night.h"
#include "../../assets/library/characters/officer_dot.h"
#include "../../assets/library/effects/effects.h"
#include "../../assets/library/environments/attic_bedroom.h"
#include "../../assets/library/environments/bakery_room.h"
#include "../../assets/library/environments/doctor_office.h"
#include "../../assets/library/environments/rooftop_night.h"
using namespace rk;
using namespace lib;

namespace {
using W = std::shared_ptr<World>;
using A = std::shared_ptr<Actor>;
A put(W& w, const char* who, vec3 at, double base = 0) { auto a = w->keep(std::make_shared<Actor>(who, ActorOpt{.at = at, .base = base})); w->add(a->node); return a; }
struct Stage { W w; BakeryRoom room; };
Stage bakery(BakeryRoomOpt o = {}, bool lampsOn = false) {
  Stage s; s.w = std::make_shared<World>(bakeryLook(o.night)); bakeryLight(*s.w, o.night); s.room = bakeryRoom(o); s.w->add(s.room.node);
  if (lampsOn) { s.room.bulb->s.emit = 1.3; s.w->lamps = {{{-0.4, 2.5, -1.2}, hex("#ffc070"), 0.9, 7}, {{1.6, 2.5, -1.2}, hex("#ffc070"), 0.8, 7}, {{-0.6, 2.9, 1.4}, hex("#ffb45e"), 0.9, 7}}; s.w->look.face.cast = "#fbeadb"; }
  return s;
}
const vec3 SPY{0.95, 1.02, -1.68};   // where the baguette lies in wait
const std::vector<vec3> TRAIL{{-3.3, 0.012, 1.1}, {-1.6, 0.012, 0.95}, {0.3, 0.012, 0.35}, {1.7, 0.012, -0.35}, {2.6, 0.012, -0.2}, {3.15, 0.012, -0.32}};

// ------------------------------------------------------------------ the mystery
W creepShot() {
  auto w = std::make_shared<World>("street"); breathe(*w, {.place = "city", .time = "night", .strength = 1.1}); w->add(cityStreet());
  for (double x : {-2.6, 0.6, 9.0}) w->lamps.push_back({{x, 2.7, 6.9}, hex("#ffc070"), 2.4, 8});
  auto a = put(w, "mystery_figure", {-2.35, WALK_Y, 8.0}, PI / 2);
  a->key({.t = 0, .dur = 0, .face = "asleep", .pose = "stepIn"}).key({.t = 0.001, .dur = 2.3, .ease = "linear", .at = vec3{0.35, WALK_Y, 8.2}, .walk = 1}).key({.t = 2.35, .dur = 0.2, .pose = "stepIn", .lean = -6}); a->live(*w);
  w->nearShadow = {{-1, 0.5, 7}, 14};
  w->camera = cameraPath({{.t = 0, .p = {-3.3, 1.9, 2.7}, .look = vec3{-1.2, 1.65, 8.5}, .fov = 70, .creep = 0.2}, {.t = 1.7, .p = {-1.9, 1.5, 4.0}, .look = vec3{-0.35, 1.4, 8.4}, .fov = 70, .move = 1.5, .creep = 0.25, .ease = "soft"}});
  return w;
}
W nothingShot() {
  auto [w, room] = bakery(); auto a = put(w, "gus", {0.85, 0, -2.65});
  a->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{0.9, 0.3}, .yaw = 0.5}).key({.t = 0.35, .dur = 0.14, .ease = "back", .gaze = vec2{0, 0}, .yaw = 0, .tilt = -4});
  a->key({.t = 0.8, .dur = 0.12, .face = "surprisedL"}).key({.t = 0.85, .dur = 0.2, .ease = "back", .pose = "shrug", .tilt = 6}); a->blink({0.33, 1.5}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.55, 1.62, 0.35}, .look = vec3{1.05, 1.32, -2.6}, .fov = 68, .creep = 0.18}});
  return w;
}
W doorShot() {
  auto [w, room] = bakery({.hour = 8}); auto a = put(w, "gus", {-2.45, 0, 1.75}, PI / 2);
  a->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0.8, 0}, .yaw = 0.5, .handR = vec2{118, 78}});
  a->key({.t = 1.0, .dur = 0.14, .face = "suspicious", .tilt = 8, .lean = 5}).key({.t = 1.9, .dur = 0.1, .face = "spot"}).key({.t = 2.3, .dur = 0.06, .face = "notice", .pop = 0.7}).key({.t = 2.36, .dur = 0.18, .ease = "back", .pose = "shrug", .yaw = 0, .tilt = -3, .lean = 0}).key({.t = 2.8, .dur = 0.1, .face = "surprised"});
  a->blink({0.8, 1.87, 2.77}); a->live(*w);
  w->tick([room](double t, World&) { double k = t < 0.95 ? smoothstep(0.1, 0.95, t) : t < 1.75 ? 1 - smoothstep(0.95, 1.7, t) : 0.85 * smoothstep(1.75, 2.35, t); room.openDoor(0.12 + 1.15 * k + (t > 2.35 ? 0.04 * std::sin((t - 2.35) * 9) * std::exp(-3 * (t - 2.35)) : 0)); });
  w->nearShadow = {{-2.6, 0.8, 1}, 9};
  w->camera = cameraPath({{.t = 0, .p = {0.75, 1.55, 1.95}, .look = vec3{-2.9, 1.25, 1.15}, .fov = 68, .creep = 0.2}});
  return w;
}
W ovenShot() {
  auto [w, room] = bakery({.ovenOn = false, .brokenSign = true, .hour = 7}); auto a = put(w, "gus", {-1.45, 0, -1.75}, -0.6);
  a->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{-0.4, 0.2}, .yaw = -0.3}).key({.t = 1.3, .dur = 0.1, .face = "sad"}).key({.t = 1.34, .dur = 0.18, .pose = "point", .yaw = -0.5}).key({.t = 2.6, .dur = 0.2, .face = "tired", .pose = "slump"});
  a->key({.t = 3.42, .dur = 0.08, .face = "spot", .pose = "relaxed", .gaze = vec2{-0.9, 0}}).key({.t = 3.75, .dur = 0.06, .face = "shock", .pop = 1}).key({.t = 3.8, .dur = 0.16, .ease = "back", .pose = "armsUp", .yaw = -0.35, .lean = 6}); a->blink({0.7, 2.0, 3.72}); a->live(*w);
  w->tick([room](double t, World& q) { double k = smoothstep(3.35, 3.6, t) * (1 + 0.12 * std::sin(t * 17)); room.heat(0.75 * k); q.lamps.clear(); if (k > 0) q.lamps.push_back({{-2.4, 1.3, -2.3}, hex("#ff9a3c"), 1.3 * k, 5}); double f = t - 3.5; room.sign->rot = quat::axis({0, 0, 1}, f < 0 ? 0.05 * std::sin(t * 1.6) : -0.55 * std::min(1.0, f * 7) + 0.16 * std::sin(f * 13) * std::exp(-3 * f)); });
  puffs(*w, {.from = {-2.4, 2.2, -2.9}, .v = {0.1, 0.9, 0.5}, .spread = 0.5, .start = 3.4, .every = 0.04, .life = 1.2, .size = 0.3, .count = 24, .col = "#fff3df", .gravity = 0.3, .solid = 0.5});
  w->nearShadow = {{-2, 0.8, -2.4}, 9};
  w->camera = cameraPath({{.t = 0, .p = {-2.7, 1.5, 1.3}, .look = vec3{-2.05, 1.42, -2.6}, .fov = 68, .creep = 0.1}, {.t = 3.9, .p = {-2.35, 1.5, 0.35}, .look = vec3{-1.72, 1.4, -2.4}, .fov = 68, .move = 0.7, .creep = 0.12, .ease = "soft"}});
  return w;
}
W taxesShot() {
  auto [w, room] = bakery({.hour = 8, .minute = 20}); N p = paperStack("TAXES", "DONE", 16); p->pos = {0.95, 1.025, -1.78}; w->add(p); auto a = put(w, "gus", {0.95, 0, -2.62});
  a->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed", .gaze = vec2{0, 0.8}, .pitch = 0.25}).key({.t = 1.75, .dur = 0.1, .face = "dazed", .gaze = vec2{0, 0.5}}).key({.t = 2.1, .dur = 0.16, .ease = "back", .gaze = vec2{0, 0}, .pitch = 0, .tilt = 7}).key({.t = 2.4, .dur = 0.06, .face = "shock", .pose = "seesIt", .pop = 1}); a->blink({2.37}); a->live(*w);
  w->nearShadow = {{0.9, 1, -2}, 7};
  w->camera = cameraPath({{.t = 0, .p = {0.8, 1.98, -1.22}, .look = vec3{0.95, 1.05, -1.84}, .roll = 0.06, .fov = 62, .creep = 0.09}, {.t = 1.9, .p = {0.75, 1.68, 0.0}, .look = vec3{0.95, 1.3, -2.6}, .fov = 66, .move = 0.75, .creep = 0.15, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ the police
W policeShot() {
  auto w = std::make_shared<World>("cityDay"); w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city"}); w->add(cityStreet());
  auto car = std::make_shared<PoliceCar>(policeCar()); w->keep(car); w->add(car->car->node); auto a = put(w, "gus", {2.35, WALK_Y, 6.9}, PI);
  a->key({.t = 0, .dur = 0, .face = "nervous", .pose = "wave", .gaze = vec2{0.6, 0}, .yaw = 0.3}).key({.t = 0.7, .dur = 0.14, .face = "talk", .pose = "armsUp", .talk = "worried"}); a->live(*w);
  w->tick([car](double t, World& q) { double u = clamp(t / 1.15), s = 1 - (1 - u) * (1 - u), x = -11 + 10.3 * s, brake = smoothstep(0.55, 0.95, t) * (1 - smoothstep(1.15, 1.35, t)); car->car->put(x, 0, 2.5, 0); car->car->node->rot = quat::axis({0, 0, 1}, -0.035 * brake); car->car->roll(x); car->car->brakelights(brake); car->blink(t, q); });
  w->nearShadow = {{-1, 0.5, 5}, 16};
  w->camera = cameraPath({{.t = 0, .p = {1.7, 1.55, -3.9}, .look = vec3{0.15, 1.05, 3.4}, .fov = 70, .creep = 0.35}});
  return w;
}
struct Talk { W w; A dot, gus; };
Talk station() { auto [w, room] = bakery({.hour = 10}); Talk s{w, put(w, "officer_dot", {-1.0, 0, -0.55}, 0.45), put(w, "gus", {0.62, 0, -0.55}, -0.45)}; return s; }
W notesShot() {
  Talk s = station(); N pad = notepad(); pad->scl = {1.15, 1.15, 1.15}; s.w->add(pad); pad->pos = {-0.72, 1.02, -0.2}; pad->rot = euler(-0.35, 0.25, -0.08);
  s.dot->key({.t = 0, .dur = 0, .face = "stern", .pose = "relaxed", .gaze = vec2{0.35, 0.9}, .yaw = 0.15, .pitch = 0.22, .gripR = vec3{-0.66, 0.92, -0.17}}).key({.t = 0.75, .dur = 0.1, .face = "suspicious", .tilt = 6}).key({.t = 1.2, .dur = 0.12, .gaze = vec2{0.9, 0}, .yaw = 0.4, .pitch = 0}); s.dot->blink({0.5, 1.17}); s.dot->live(*s.w);
  s.gus->key({.t = 0, .dur = 0, .face = "nervous", .pose = "relaxed"}); s.gus->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {-0.55, 1.5, 1.55}, .look = vec3{-0.82, 1.13, -0.5}, .fov = 68, .creep = 0.15}}); return s.w;
}
W arrestShot() {
  Talk s = station();
  s.dot->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "handOnHip", .gaze = vec2{0.8, 0}, .yaw = 0.45, .talk = "calm"}).key({.t = 1.3, .dur = 0.16, .pose = "point", .tilt = 5}).key({.t = 2.35, .dur = 0.1, .face = "deadpan", .talk = "off"}); s.dot->blink({0.65, 2.32}); s.dot->live(*s.w);
  s.gus->key({.t = 0, .dur = 0, .face = "nervous", .pose = "relaxed", .gaze = vec2{-0.8, 0}, .yaw = -0.45}).key({.t = 0.8, .dur = 0.12, .face = "cheerful", .pitch = 0.2}).key({.t = 1.0, .dur = 0.12, .pitch = -0.05}).key({.t = 1.2, .dur = 0.12, .pitch = 0.2}).key({.t = 1.4, .dur = 0.12, .pitch = 0}).key({.t = 1.95, .dur = 0.08, .face = "spot"}).key({.t = 2.1, .dur = 0.16, .ease = "back", .face = "nervous", .pose = "shrug", .yaw = -0.1}); s.gus->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {0.25, 1.45, 2.7}, .look = vec3{-0.18, 1.2, -0.55}, .fov = 68, .creep = 0.14}}); return s.w;
}

// ------------------------------------------------------------------ the trap
W flourShot() {
  auto [w, room] = bakery({.night = true, .ovenOn = false, .hour = 9, .minute = 30, .flour = true}, true); auto a = put(w, "gus", {-0.35, 0, 0.1}); N bag = group({flourBag()}); bag->kids[0]->pos = {0, -0.2, 0}; w->add(bag);
  a->key({.t = 0, .dur = 0, .face = "mean", .pose = "relaxed", .gripL = vec3{-0.53, 0.88, 0.42}, .gripR = vec3{-0.17, 0.88, 0.42}}).key({.t = 1.55, .dur = 0.12, .face = "grin", .pop = 0.5}).key({.t = 1.6, .dur = 0.3, .yaw = 0.35, .tilt = 6}).key({.t = 2.4, .dur = 0.35, .yaw = -0.35, .tilt = -6}).key({.t = 2.9, .dur = 0.12, .face = "laugh"}); a->blink({1.0}); a->live(*w);
  w->tick([bag, room](double t, World&) { double k = smoothstep(1.3, 1.6, t); bag->pos = {-0.35 + 0.1 * k * std::sin(t * 7), 0.86 + 0.02 * std::sin(t * 9), 0.45}; bag->rot = euler(1.95 * k, 0, 0.12 * std::sin(t * 7) * k); double s = 0.02 + 0.98 * smoothstep(1.65, 3.3, t); room.flour->scl = {s, 1, s}; });
  puffs(*w, {.from = {-0.35, 0.72, 0.75}, .v = {0, -1.1, 0.35}, .spread = 0.3, .start = 1.55, .every = 0.03, .life = 0.6, .size = 0.17, .count = 60, .gravity = -0.3, .solid = 0.95});
  puffs(*w, {.from = {-0.4, 0.14, 0.9}, .v = {0, 0.3, 0.1}, .spread = 1.5, .start = 1.8, .every = 0.045, .life = 1.3, .size = 0.42, .count = 30, .col = "#fff1dc", .gravity = 0, .seed = 4, .solid = 0.4});
  w->camera = cameraPath({{.t = 0, .p = {0.15, 1.45, 2.75}, .look = vec3{-0.3, 1.18, 0.1}, .fov = 68, .creep = 0.15}, {.t = 2.5, .p = {0.75, 2.15, 4.0}, .look = vec3{-0.35, 0.95, 0.2}, .fov = 70, .move = 1.1, .creep = 0.05, .ease = "soft"}});
  return w;
}
W baguetteShot() {
  auto [w, room] = bakery({.night = true, .ovenOn = false, .hour = 9, .minute = 45, .flour = true}, true); auto b = std::make_shared<BaguetteCamera>(baguetteCamera()); w->keep(b); b->node->pos = SPY; b->node->scl = {0.74, 0.74, 0.74}; w->add(b->node); auto a = put(w, "gus", {0.98, 0, -2.6});
  a->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .gaze = vec2{-0.5, 0.8}, .pitch = 0.1, .gripL = vec3{0.76, 1.12, -1.85}}).key({.t = 0.95, .dur = 0.14, .gripL = vec3{0.62, 1.2, -2.3}}).key({.t = 1.15, .dur = 0.1, .face = "wink", .gaze = vec2{0, 0}, .pitch = 0}).key({.t = 1.2, .dur = 0.16, .ease = "back", .tilt = 7}); a->live(*w);
  w->tick([b](double t, World&) { b->lamp->s.emit = std::fmod(t, 0.5) < 0.25 ? 3.5 : 0.1; b->node->rot = euler(0, 0.35 * (1 - ease(clamp(t / 0.8), "back")), 0); });
  w->nearShadow = {{0, 1.3, -2}, 6};
  w->camera = cameraPath({{.t = 0, .p = {0.72, 1.5, -0.35}, .look = vec3{0.93, 1.13, -2.0}, .fov = 60, .creep = 0.12}});
  return w;
}
W bedShot() {
  auto w = std::make_shared<World>(bedroomLook(true)); bedroomLight(*w, true); auto q = std::make_shared<Bedroom>(atticBedroom()); w->keep(q); layDown(*q, "gus"); w->add(q->node);
  N hat = group({mesh(coneGeo(0.13, 0.36, 22), flatMat("#c0453c"), {0, 0.12, 0}), mesh(torusGeo(0.125, 0.035, 10, 26), flatMat("#f3ead6"), {0, -0.05, 0}, euler(PI / 2, 0, 0)), mesh(sphereGeo(0.05, 14, 10), flatMat("#f3ead6"), {0, 0.32, 0})}); hat->pos = {0.68, 0.92, -1.5}; hat->rot = euler(0.1, 0, -0.35); w->add(hat);   // the nightcap waits on the bedpost
  w->tick([q](double t, World&) { q->breath(t); }); zzz(*w, [](double) { return vec3{-1.35, 1.3, -1.6}; }, 0.26);
  w->camera = cameraPath({{.t = 0, .p = {0.1, 1.75, 1.5}, .look = vec3{-0.8, 0.98, -2.0}, .fov = 66, .creep = 0.2}});
  return w;
}
W clickShot() {
  auto [w, room] = bakery({.night = true, .ovenOn = false, .hour = 2, .flour = true}); const double SNAP = 1.3; w->look.expo *= 0.85; w->lamps = {{{-3.4, 2.3, 0.6}, hex("#8fb0ff"), 1.4, 6}};
  auto b = std::make_shared<BaguetteCamera>(baguetteCamera()); w->keep(b); b->node->pos = SPY; b->node->scl = {0.74, 0.74, 0.74}; w->add(b->node); auto a = put(w, "mystery_figure", {-1.75, 0, 0.5}, PI / 2); auto star = std::make_shared<Star>(8, true); w->keep(star); w->add(star->node); room.openDoor(1.1);
  a->key({.t = 0, .dur = 0, .face = "asleep", .pose = "stepIn"}).key({.t = 0.001, .dur = 1.6, .ease = "linear", .at = vec3{-0.2, 0, 0.2}, .walk = 1}); a->live(*w);
  w->tick([=](double t, World& q) { b->lamp->s.emit = std::fmod(t, 0.4) < 0.2 ? 3.5 : 0.2; double k = flashAt(t, SNAP); q.flash = 0.8 * k; q.lamps.resize(1); if (k > 0) q.lamps.push_back({{0.95, 1.7, -1.2}, {0.9, 0.95, 1}, 6 * k, 8}); });
  w->lateTick([=](double t, World& q) { star->show(flashAt(t, SNAP), b->node->pos + b->lens, 1.8, q, 0.12); });
  w->camera = cameraPath({{.t = 0, .p = {0.65, 1.55, 3.25}, .look = vec3{-0.45, 1.6, -1.5}, .fov = 70, .creep = 0.25}});
  return w;
}

// ------------------------------------------------------------------ the footprints
void addPrints(Stage& s) { s.w->add(footprints(TRAIL, 0.4)); for (int i = 0; i < BakeryRoom::STEPS; i++) { vec3 p = BakeryRoom::stair(i); p.x += i % 2 ? 0.12 : -0.12; N f = footprints({p + vec3{0, 0.004, 0.13}, p + vec3{0, 0.004, -0.2}}, 0.4, "rgba(255,251,240,.96)"); s.w->add(f); } }
W printsShot() {
  Stage s = bakery({.hour = 6, .minute = 30, .flour = true}); auto& w = s.w; addPrints(s); auto a = put(w, "gus", {-0.55, 0, -0.35});
  a->key({.t = 0, .dur = 0, .face = "spot", .pose = "duck", .gaze = vec2{-0.4, 0.9}, .yaw = -0.3, .pitch = 0.3}).key({.t = 1.3, .dur = 0.12, .face = "suspicious"}).key({.t = 1.6, .dur = 0.35, .gaze = vec2{0.5, 0.9}, .yaw = 0.35}).key({.t = 2.2, .dur = 0.08, .face = "surprised", .pose = "relaxed", .gaze = vec2{0, 0.9}, .pop = 0.7}).key({.t = 2.6, .dur = 0.12, .face = "nervous", .gaze = vec2{0, 0}, .pitch = 0}); a->blink({1.0, 2.17}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-2.5, 1.0, 2.5}, .look = vec3{-1.8, 0.1, 0.8}, .fov = 66, .creep = 0.2}, {.t = 1.5, .p = {-0.9, 1.35, 2.75}, .look = vec3{-0.6, 0.72, 0.1}, .fov = 68, .move = 1.3, .creep = 0.18, .ease = "soft"}});
  return w;
}
W trailShot() {
  Stage s = bakery({.hour = 6, .minute = 32, .flour = true}); auto& w = s.w; addPrints(s); auto a = put(w, "gus", {0.1, 0, -0.75}, PI / 2);
  a->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "stepIn", .gaze = vec2{0.6, 0.8}}).key({.t = 0.001, .dur = 1.4, .ease = "linear", .at = vec3{2.1, 0, -0.75}, .walk = 1}).key({.t = 1.45, .dur = 0.1, .face = "spot", .pose = "relaxed", .gaze = vec2{0.7, -0.8}, .pitch = -0.2}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-0.5, 1.35, 2.7}, .look = vec3{1.0, 0.75, -0.5}, .fov = 70, .creep = 0.1}, {.t = 1.35, .p = {2.0, 1.6, 2.3}, .look = vec3{2.75, 1.05, -1.2}, .fov = 70, .move = 1.2, .ease = "soft"}, {.t = 2.2, .p = {3.15, 2.75, 1.0}, .look = vec3{3.3, 2.2, -3.0}, .fov = 70, .move = 0.8, .creep = 0.3, .ease = "soft"}});
  return w;
}
W bedroomShot() {
  auto w = std::make_shared<World>(bedroomLook(false)); bedroomLight(*w, false); auto q = std::make_shared<Bedroom>(atticBedroom({.night = false, .tucked = false})); w->keep(q); w->add(q->node); w->add(footprints({{2.9, 0.03, 0.15}, {1.4, 0.03, 0.2}, {0.1, 0.03, -0.55}, {-0.45, 0.03, -1.3}}, 0.4, "rgba(255,251,240,.97)")); auto a = put(w, "gus", {2.1, 0, -0.5}, -PI / 2);
  a->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "relaxed", .gaze = vec2{-0.5, 0.8}}).key({.t = 0.001, .dur = 0.75, .ease = "linear", .at = vec3{1.35, 0, -0.75}, .walk = 1}).key({.t = 0.85, .dur = 0.08, .face = "spot", .gaze = vec2{-0.9, 0.2}, .yaw = -0.5}).key({.t = 1.2, .dur = 0.06, .face = "shock", .pop = 1}).key({.t = 1.24, .dur = 0.16, .ease = "back", .pose = "seesIt", .yaw = -0.2}); a->blink({1.17}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {-0.35, 2.0, 2.85}, .look = vec3{0.7, 0.75, -1.0}, .fov = 70, .creep = 0.22}});
  return w;
}

// ------------------------------------------------------------------ the photo
Key asleepWithWrench() { Key k; k.face = "asleep"; k.pose = "relaxed"; k.tilt = 7; k.handR = vec2{140, 14}; return k; }
N thePhoto() {
  return photoPrint("gus_night", asleepWithWrench(), [](Canvas& c) { c.fillStyle("#2c3778"); c.fillRect(0, 0, 1080, 1100); for (int i = 0; i < 3; i++) { c.fillStyle("#5b3f4a"); c.fillRect(60, 250 + i * 190, 960, 22); for (int k = 0; k < 7; k++) ell(c, 130 + k * 140, 226 + i * 190, 56, 26, 0, bothInk(Rgba("#a9774a"), Rgba("#33262a"), 6)); } c.fillStyle("#e8e4f0"); c.fillRect(60, 880, 960, 200); },
    [](Canvas& c) { const double x = 744, y = 586; c.save(); c.translate(x, y); c.rotate(0.18); c.fillStyle("#33262a"); c.beginPath(); c.roundRect(-20, -120, 40, 200, 14); c.fill(); c.fillStyle("#c8372c"); c.beginPath(); c.roundRect(-13, -112, 26, 186, 9); c.fill(); poly(c, {{-18, -110}, {18, -110}, {56, -166}, {52, -226}, {22, -240}, {22, -186}, {-22, -186}, {-22, -240}, {-52, -226}, {-56, -166}}); paint(c, bothInk(Rgba("#c3ccd8"), Rgba("#33262a"), 9)); c.restore(); ell(c, x, y, 26, 26, 0, fillInk(Rgba("#33262a"))); });
}
W photoShot() {
  auto [w, room] = bakery({.hour = 7, .flour = true}); auto a = put(w, "gus", {0.1, 0, 0}); N p = group({thePhoto()}); w->add(p);
  auto veil = [&](double x, double y, double h) { auto m = uniqueMat("#1a1f3c", {.pattern = Pat::None, .local = true, .blend = Blend::Alpha, .depthWrite = false, .offset = -6}); auto n = mesh(planeGeo(0.32, h), m, {x, y, 0.0075}); n->cast = false; n->order = 3; p->kids[0]->add(n); return m; }; Mat low = veil(0, -0.0595, 0.141), cap = veil(0, 0.141, 0.098), face = veil(0, 0.0515, 0.083);     // an instant photo: body, nightcap, and the face last of all
  a->key({.t = 0, .dur = 0, .face = "nervous", .pose = "relaxed", .gaze = vec2{0.1, 0.9}, .pitch = 0.12, .gripR = vec3{0.38, 0.86, 0.3}}).key({.t = 0.75, .dur = 0.1, .face = "spot", .tilt = -4}).key({.t = 1.15, .dur = 0.12, .face = "suspicious"}); a->blink({0.4, 1.12}); a->live(*w);
  w->tick([=](double t, World&) { double k = ease(clamp((t - 1.3) / 0.45), "inOut"); p->pos = mix(vec3{0.22, 0.97, 0.34}, vec3{0.12, 1.22, 0.5}, k); p->rot = euler(-0.18 * (1 - k), PI * (1 - k), -0.05 + 0.02 * std::sin(t * 2.2)); low->s.opacity = 1 - smoothstep(1.85, 2.5, t); cap->s.opacity = 1 - smoothstep(2.35, 2.95, t); face->s.opacity = 1 - smoothstep(4.0, 4.7, t); });
  w->nearShadow = {{0.1, 1, 0.2}, 6};
  w->camera = cameraPath({{.t = 0, .p = {0.32, 1.5, 2.15}, .look = vec3{0.14, 1.25, 0}, .fov = 66, .creep = 0.12}, {.t = 2.0, .p = {0.14, 1.24, 1.27}, .look = vec3{0.12, 1.17, 0.5}, .fov = 60, .move = 0.75, .creep = 0.02, .ease = "soft"}});
  return w;
}
W itsgusShot() {
  auto [w, room] = bakery({.hour = 7, .flour = true}); auto a = put(w, "gus", {0.1, 0, 0});
  a->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed"}).key({.t = 0.22, .dur = 0.06, .face = "terror", .pop = 1}).key({.t = 0.26, .dur = 0.14, .ease = "back", .pose = "seesIt", .tilt = -5}).key({.t = 1.05, .dur = 0.1, .face = "nervousPeak", .sweat = 1, .shake = 1}); a->live(*w);
  w->camera = cameraPath({{.t = 0, .p = {0.25, 1.5, 2.2}, .look = vec3{0.1, 1.24, 0}, .fov = 66}, {.t = 0.4, .p = {0.2, 1.48, 1.55}, .look = vec3{0.1, 1.32, 0}, .roll = 0.03, .fov = 66, .move = 0.2, .creep = 0.12, .ease = "out"}});
  return w;
}
W lampShot() {
  auto w = std::make_shared<World>("street"); breathe(*w, {.place = "city", .time = "night", .strength = 0.9}); w->add(cityStreet()); w->look.face.cast = "#f0e6f2"; const double expo = w->look.expo; auto a = put(w, "gus_night", {-7.15, WALK_Y, 6.35}, PI); N tool = wrench(1.25); w->add(tool); const double HIT = 2.72; struct Shine { Star star{8, true, "#ffd890"}; double k = 0; }; auto shine = w->keep(std::make_shared<Shine>()); w->add(shine->star.node);
  auto hand = [HIT](double t) { double up = smoothstep(1.9, 2.35, t) * (1 - ease(clamp((t - 2.55) / 0.15), "in")), bounce = t > HIT ? 0.09 * std::sin((t - HIT) * 16) * std::exp(-6 * (t - HIT)) : 0; return vec3{-7.55 + 0.22 * up + std::fabs(bounce), 1.0 + 0.45 * up, 6.12}; };
  a->key({.t = 0, .dur = 0, .face = "asleep", .pose = "relaxed", .tilt = 8}); for (int i = 0; i <= 60; i++) a->key({.t = i * 0.075, .dur = 0.075, .ease = "linear", .settle = 0, .gripL = hand(i * 0.075)}); a->key({.t = 1.0, .dur = 0.5, .tilt = -5}).key({.t = 2.75, .dur = 0.12, .tilt = 6, .pop = 0.4}).key({.t = 3.3, .dur = 0.2, .mouth = "softSmile"}); a->live(*w);
  w->tick([=](double t, World& q) { vec3 h = hand(t); tool->pos = h + vec3{0.0, 0.05, -0.06}; tool->rot = euler(0, PI, 0.9 - 0.9 * smoothstep(1.9, 2.3, t) + 1.0 * smoothstep(2.55, HIT, t)); q.lamps.clear(); const double x[] = {-8, -2, 3.5, 9, 23}; double on = 0; for (int i = 0; i < 5; i++) { double u = t - HIT - i * 0.16, k = u < 0 ? 0 : u < 0.07 ? 1.2 : u < 0.14 ? 0.3 : 1; if (i == 0) on = k; if (k > 0) q.lamps.push_back({{x[i], i ? 2.7 : 6.3, i ? 6.9 : 4.1}, hex("#ffc070"), (i ? 3.2 : 26) * k, i ? 9.0 : 14.0}); } q.look.lamp = on; q.look.expo = expo * (2.3 - 0.95 * std::min(1.0, on)); q.lamps.push_back({{-6.4, 2.4, 4.4}, hex("#9fb2ff"), 5.5 * (1 - 0.75 * std::min(1.0, on)), 8}); q.lamps.push_back({{-7.6, 3.4, 5.6}, hex("#7f98ff"), 6 * (1 - std::min(1.0, on)) + 0.01, 8}); shine->k = on; }); w->lateTick([shine](double, World& q) { shine->star.show(std::min(1.0, 0.8 * shine->k), {-8, 6.95, 3.98}, 3.4, q, 0.2); });
  zzz(*w, [](double) { return vec3{-7.35, 2.05, 6.3}; }, 0.24, {-0.3, 0.62, 0}); w->nearShadow = {{-7, 0.5, 6.5}, 14};
  w->camera = cameraPath({{.t = 0, .p = {-6.2, 1.5, 3.4}, .look = vec3{-7.2, 1.32, 6.4}, .fov = 68, .creep = 0.12}, {.t = 3.5, .p = {-5.3, 1.3, 2.0}, .look = vec3{-7.25, 1.6, 6.3}, .fov = 76, .move = 0.95, .creep = -0.1, .ease = "soft"}});
  return w;
}

// ------------------------------------------------------------------ the cure
struct Visit { W w; A doc, gus; };
Visit visit() { auto w = std::make_shared<World>("office"); officeLight(*w); w->add(doctorOffice()); return {w, put(w, "doctor_fern", {-0.72, 0, -0.6}, 0.45), put(w, "gus", {0.62, 0, -0.6}, -0.45)}; }
W doctorShot() {
  Visit s = visit(); s.doc->key({.t = 0, .dur = 0, .face = "talk", .pose = "relaxed", .gaze = vec2{0.6, 0}, .yaw = 0.35, .talk = "calm"}).key({.t = 0.75, .dur = 0.16, .ease = "back", .pose = "point", .tilt = 4}).key({.t = 1.7, .dur = 0.16, .face = "cheerful", .pose = "hipsHands", .talk = "off"}); s.doc->blink({0.6, 1.67}); s.doc->live(*s.w);
  s.gus->key({.t = 0, .dur = 0, .face = "tired", .pose = "slump", .gaze = vec2{-0.7, 0}, .yaw = -0.35}).key({.t = 1.1, .dur = 0.12, .face = "relieved", .pose = "relaxed"}).key({.t = 1.85, .dur = 0.08, .face = "spot"}); s.gus->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {0.2, 1.48, 2.75}, .look = vec3{0.0, 1.24, -0.6}, .fov = 68, .creep = 0.15}}); return s.w;
}
W thinkShot() {
  Visit s = visit(); s.doc->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "hipsHands", .yaw = 0.4}); s.doc->live(*s.w);
  s.gus->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "think", .gaze = vec2{0.7, -0.8}, .yaw = 0.25, .pitch = -0.15}).key({.t = 0.6, .dur = 0.14, .gaze = vec2{-0.7, -0.8}, .yaw = -0.2, .tilt = 6}); s.gus->blink({0.57}); s.gus->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {0.87, 1.5, 1.25}, .look = vec3{0.63, 1.29, -0.6}, .fov = 66, .creep = 0.2}}); return s.w;
}
W mondayShot() {
  Visit s = visit(); s.gus->key({.t = 0, .dur = 0, .face = "grin", .pose = "shrug", .gaze = vec2{-0.8, 0}, .yaw = -0.5, .lean = -5, .talk = "happy"}).key({.t = 0.75, .dur = 0.16, .ease = "back", .tilt = -8}).key({.t = 1.15, .dur = 0.1, .face = "grin", .talk = "off"}); s.gus->live(*s.w);
  s.doc->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "hipsHands", .gaze = vec2{0.8, 0}, .yaw = 0.4}).key({.t = 0.85, .dur = 0.08, .face = "surprised", .pop = 0.7}).key({.t = 0.9, .dur = 0.16, .pose = "relaxed", .tilt = -6}); s.doc->blink({0.82}); s.doc->live(*s.w);
  s.w->camera = cameraPath({{.t = 0, .p = {-0.5, 1.45, 2.5}, .look = vec3{0.0, 1.24, -0.6}, .fov = 68, .creep = 0.18}}); return s.w;
}
W roofShot() {
  auto w = std::make_shared<World>("night"); rooftopLight(*w); w->add(rooftop()); auto a = put(w, "gus_night", {-0.35, 0, -0.75}); N tool = wrench(1.3), box = toolbox(); box->pos = {-1.35, 0, 0.1}; box->rot = euler(0, 0.4, 0); w->add(tool); w->add(box);
  auto beat = [](double t) { return 0.5 + 0.5 * std::cos(t * 2 * PI / 0.55); }; auto hand = [beat](double t) { double k = std::pow(beat(t), 0.7); return vec3{0.24 - 0.05 * k, 0.3 + 0.5 * k, -0.45}; };
  a->key({.t = 0, .dur = 0, .face = "asleep", .pose = "hugLow", .tilt = 6}); for (int i = 0; i <= 80; i++) a->key({.t = i * 0.05, .dur = 0.05, .ease = "linear", .settle = 0, .gripR = hand(i * 0.05)}); a->key({.t = 1.5, .dur = 0.3, .mouth = "softSmile"}); a->live(*w);
  w->tick([=](double t, World&) { double k = beat(t); tool->pos = hand(t) + vec3{0.05, 0.03, 0.04}; tool->rot = euler(0, 0, -1.5 + 1.2 * k); }); zzz(*w, [](double) { return vec3{0.0, 1.6, -0.7}; }, 0.26);
  w->camera = cameraPath({{.t = 0, .p = {0.55, 1.25, 2.2}, .look = vec3{-0.1, 1.05, -0.7}, .fov = 66, .creep = -0.05}, {.t = 2.1, .p = {1.0, 2.0, 4.3}, .look = vec3{0.25, 1.9, -1.4}, .fov = 70, .move = 1.7, .creep = -0.15, .ease = "soft"}});
  return w;
}
}  // namespace

RK_SCENE(night_baker) {
  Film f = joinShots({{"creep", 3.0, creepShot}, {"nothing", 1.7, nothingShot}, {"door", 3.4, doorShot}, {"oven", 4.7, ovenShot}, {"taxes", 3.1, taxesShot}, {"police", 1.7, policeShot}, {"notes", 1.6, notesShot}, {"arrest", 2.7, arrestShot}, {"flour", 3.6, flourShot}, {"baguette", 1.9, baguetteShot}, {"bed", 1.7, bedShot}, {"click", 1.8, clickShot}, {"prints", 3.0, printsShot}, {"trail", 2.3, trailShot}, {"bedroom", 1.9, bedroomShot}, {"photo", 5.0, photoShot}, {"itsgus", 1.4, itsgusShot}, {"lamp", 4.3, lampShot}, {"doctor", 2.3, doctorShot}, {"think", 1.2, thinkShot}, {"monday", 1.4, mondayShot}, {"roof", 2.7, roofShot}});
  f.captions = {
#include "captions.inc"
  };
  return f;
}
