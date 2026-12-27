// Ivy shares her umbrella with a duckling, then carries it home after a gust.
#include "kit.h"
using namespace rk;

namespace {
constexpr double Z = -7.5;

std::shared_ptr<World> rainyStreet() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  w->look.clouds = 0.95;
  breathe(*w, {.place = "city", .time = "morning", .weather = "rain", .strength = 1.15});
  w->add(cityStreet());
  w->add(parked({{-9, 0, 4.35, 0, "#1f4fa8", "sedan"}, {4, 0, 4.35, 0, "#8a1a26", "estate"}}));
  w->nearShadow = {{-1.2, 0.5, Z}, 14};
  return w;
}

std::shared_ptr<Actor> ivy(World& w, vec3 at) {
  auto a = w.keep(std::make_shared<Actor>("ivy", ActorOpt{.at = at, .base = PI / 2}));
  w.add(a->node);
  return a;
}

N umbrella(vec3 at) {
  auto u = group();
  u->add(mesh(coneGeo(0.68, 0.34, 24, true), surf("#cf3647", {.side = Side::Double}), {0, 0, 0}));
  u->add(mesh(cylinderGeo(0.024, 0.024, 1.25, 12), surf("#493b35"), {0, -0.68, 0}));
  u->pos = at;
  return u;
}

N duckling(vec3 at) {
  auto d = group();
  Mat yellow = surf("#f2c84b"), orange = surf("#e58232"), eye = surf("#25252a");
  d->add(mesh(sphereGeo(0.24, 18, 12), yellow, {0, 0.25, 0}));
  d->add(mesh(sphereGeo(0.17, 18, 12), yellow, {0.1, 0.48, 0}));
  d->add(mesh(sphereGeo(0.055, 12, 8), orange, {0.25, 0.43, 0}));
  d->add(mesh(sphereGeo(0.025, 10, 8), eye, {0.19, 0.54, -0.12}));
  d->add(mesh(sphereGeo(0.025, 10, 8), eye, {0.19, 0.54, 0.12}));
  d->pos = at;
  return d;
}

void camera(World& w, vec3 p, vec3 lookAt, double fov = 70) {
  w.camera = cameraPath({{.t = 0, .p = p, .look = lookAt, .fov = fov, .creep = 0.08}});
}

std::shared_ptr<World> rainShot() {
  auto w = rainyStreet();
  auto a = ivy(*w, {-2.8, WALK_Y, Z});
  N u = umbrella({-2.8, WALK_Y + 1.95, Z});
  w->add(u);
  a->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed"});
  a->key({.t = 0.001, .dur = 2.5, .ease = "linear", .at = vec3{-1.4, WALK_Y, Z}, .walk = 1});
  a->key({.t = 2.3, .dur = 0.08, .face = "spot", .gaze = vec2{0.2, 0.85}});
  a->live(*w);
  w->tick([u](double t, World&) {
    u->pos = {-2.8 + 1.4 * clamp(t / 2.5), WALK_Y + 1.95, Z};
    u->rot = quat::axis({0, 0, 1}, 0.05 * std::sin(2.5 * t));
  });
  camera(*w, {1.0, 1.55, -4.9}, {-1.7, 1.25, Z}, 72);
  return w;
}

std::shared_ptr<World> duckShot() {
  auto w = rainyStreet();
  auto a = ivy(*w, {-1.4, WALK_Y, Z});
  N u = umbrella({-1.4, WALK_Y + 1.95, Z});
  N puddle = mesh(circleGeo(0.48), surf("#6d9ba4", {.opacity = 0.72}), {-0.25, 0.17, Z}, euler(-PI / 2, 0, 0));
  N d = duckling({-0.25, WALK_Y, Z});
  w->add(u); w->add(puddle); w->add(d);
  a->key({.t = 0, .dur = 0, .face = "spot", .pose = "relaxed", .gaze = vec2{0.25, 0.9}});
  a->key({.t = 0.45, .dur = 0.16, .ease = "back", .pitch = 0.22, .tilt = -3});
  a->key({.t = 0.85, .dur = 0.18, .face = "sad", .pose = "duck"});
  a->key({.t = 1.75, .dur = 0.16, .face = "happy", .pose = "relaxed"});
  a->blink({0.9, 2.45});
  a->live(*w);
  w->tick([u, d](double t, World&) {
    u->rot = quat::axis({0, 0, 1}, 0.04 * std::sin(2 * t));
    d->pos.y = WALK_Y + 0.025 * std::sin(8 * t);
    d->rot = quat::axis({0, 0, 1}, 0.05 * std::sin(5 * t));
  });
  camera(*w, {0.9, 1.5, -4.7}, {-0.85, 1.12, Z}, 68);
  return w;
}

std::shared_ptr<World> gustShot() {
  auto w = rainyStreet();
  auto a = ivy(*w, {-1.4, WALK_Y, Z});
  N u = umbrella({-1.0, WALK_Y + 1.95, Z});
  N d = duckling({-0.25, WALK_Y, Z});
  w->add(u); w->add(d);
  a->key({.t = 0, .dur = 0, .face = "happy", .pose = "stepIn"});
  a->key({.t = 1.65, .dur = 0.08, .face = "spot", .gaze = vec2{0.3, -0.9}});
  a->key({.t = 1.9, .dur = 0.06, .face = "surprised", .pop = 1});
  a->key({.t = 2.0, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = -4, .wind = 1});
  a->key({.t = 2.8, .dur = 0.12, .face = "nervous", .wind = 0});
  a->blink({1.85});
  a->live(*w);
  w->tick([u, d](double t, World&) {
    u->pos = {-1.0, WALK_Y + 1.95 - 0.85 * smoothstep(1.9, 2.8, t), Z};
    u->rot = quat::axis({1, 0, 0}, PI * smoothstep(2.05, 2.55, t));
    d->pos.y = WALK_Y + 0.04 * std::sin(9 * t);
  });
  camera(*w, {0.85, 1.58, -4.9}, {-0.9, 1.3, Z}, 68);
  return w;
}

std::shared_ptr<World> homeShot() {
  auto w = rainyStreet();
  auto a = ivy(*w, {-1.6, WALK_Y, Z});
  N u = umbrella({-1.1, 0.92, Z});
  N d = duckling({-1.1, 1.02, Z});
  w->add(u); w->add(d);
  a->key({.t = 0, .dur = 0, .face = "laugh", .pose = "armsUp"});
  a->key({.t = 0.001, .dur = 3.3, .ease = "linear", .at = vec3{0.2, WALK_Y, Z}, .walk = 1});
  a->key({.t = 2.5, .dur = 0.12, .face = "happy", .pose = "relaxed"});
  a->live(*w);
  w->tick([u, d](double t, World&) {
    double x = -1.1 + 1.8 * clamp(t / 3.3);
    u->pos = {x, 0.92, Z};
    u->rot = quat::axis({1, 0, 0}, PI) * quat::axis({0, 0, 1}, -0.28);
    d->pos = {x, 1.02 + 0.025 * std::sin(8 * t), Z};
  });
  camera(*w, {2.1, 1.65, -4.2}, {-0.7, 1.25, Z}, 72);
  return w;
}
}  // namespace

RK_SCENE(umbrella_rescue) {
  Film f = joinShots({{"rain", 2.7, rainShot}, {"duck", 2.3, duckShot}, {"gust", 3.9, gustShot}, {"home", 3.5, homeShot}});
  f.captions = {
      {"Rain chased", 0.18, 0.85}, {"Ivy down", 0.85, 1.55}, {"the street.", 1.55, 2.49},
      {"A duckling", 2.73, 3.4}, {"shivered in", 3.4, 4.1}, {"a puddle.", 4.1, 4.85},
      {"Ivy shared", 4.85, 5.45}, {"her umbrella.", 5.45, 6.1}, {"The wind", 6.1, 6.55},
      {"flipped it", 6.55, 7.3}, {"inside out!", 7.3, 8.78},
      {"The duckling", 8.95, 9.55}, {"took the handle,", 9.55, 10.3},
      {"and together", 10.3, 10.9}, {"they sailed", 10.9, 11.55}, {"home.", 11.55, 12.25}};
  return f;
}
