// Hand props and small furniture. Metres, origin where the hand or the shelf holds them. Everything that moves uses .local patterns.
#pragma once
#include "kit.h"
#include "kit/people_int.h"

namespace lib {
using namespace rk;
inline Mat flatMat(const std::string& col, double rough = 0.9) { return surf(col, {.pattern = Pat::None, .rough = rough, .local = true}); }
inline Mat steel(const std::string& col = "#b9c2cf") { return surf(col, {.pattern = Pat::None, .rough = 0.35, .metal = 0.5, .local = true, .env = 0.3}); }

/** prop.wrench: 0.42 m long, held in the middle, jaw up (+y), flat side to +z. */
inline N wrench(double s = 1) {
  auto g = group(); Mat m = steel("#c3ccd8"), red = flatMat("#c8372c");
  g->add(box({0.042, 0.24, 0.024}, {0, 0, 0}, red, {.r = 0.01}));
  Shape jaw; jaw.p = {{-0.026, 0.1}, {0.026, 0.1}, {0.075, 0.17}, {0.07, 0.25}, {0.03, 0.27}, {0.03, 0.2}, {-0.03, 0.2}, {-0.03, 0.27}, {-0.07, 0.25}, {-0.075, 0.17}};
  auto j = extrudeGeo(jaw, {.depth = 0.034, .bevel = 0.006}); j->translate(0, 0, -0.017); g->add(mesh(j, m)); g->add(mesh(torusGeo(0.032, 0.014, 10, 24), m, {0, -0.145, 0})); g->scl = {s, s, s}; return g;
}
/** prop.toolbox: red metal box on the ground, 0.5 m wide. */
inline N toolbox() {
  auto g = group(); Mat red = flatMat("#d23b2f", 0.5), dark = flatMat("#8e221c"), m = steel();
  g->add(box({0.5, 0.2, 0.24}, {0, 0.1, 0}, red, {.r = 0.015}), box({0.52, 0.06, 0.26}, {0, 0.225, 0}, dark, {.r = 0.015}));
  g->add(bar({-0.12, 0.26, 0}, {-0.12, 0.33, 0}, 0.02, m), bar({0.12, 0.26, 0}, {0.12, 0.33, 0}, 0.02, m), bar({-0.13, 0.33, 0}, {0.13, 0.33, 0}, 0.026, m, true));
  for (double x : {-0.15, 0.15}) g->add(box({0.05, 0.06, 0.02}, {x, 0.19, 0.125}, m, {.r = 0.004})); return g;
}
/** prop.bread: kind 0 = baguette along x (0.55 m), 1 = round loaf, 2 = bun. Bottom at y = 0. */
inline N bread(int kind = 0) {
  static Mat crust = flatMat("#c9853c"), pale = flatMat("#f0cf92"), deep = flatMat("#a8642a"); auto g = group();
  if (kind == 0) { auto b = mesh(sphereGeo(1, 20, 12), crust, {0, 0.045, 0}); b->scl = {0.29, 0.045, 0.055}; g->add(b); for (int i = -3; i <= 3; i++) { auto c = mesh(sphereGeo(1, 10, 6), pale, {i * 0.07, 0.045 + 0.036 * std::sqrt(1 - std::pow(i * 0.07 / 0.29, 2)), 0}); c->scl = {0.026, 0.012, 0.03}; c->rot = euler(0, 0.6, 0); g->add(c); } }
  else { double r = kind == 1 ? 0.13 : 0.07; auto b = mesh(sphereGeo(1, 20, 12), kind == 1 ? crust : deep, {0, r * 0.62, 0}); b->scl = {r, r * 0.68, r}; g->add(b); for (int i = -1; i <= 1; i++) { auto c = mesh(sphereGeo(1, 10, 6), pale, {i * r * 0.42, r * 1.24 - std::abs(i) * r * 0.08, 0}); c->scl = {r * 0.12, r * 0.09, r * 0.5}; g->add(c); } }
  return g;
}
/** prop.baguette_camera: a baguette with a lens in it. The lens looks along +z. `lamp` is its red light: set lamp->s.emit. */
struct BaguetteCamera { N node; Mat lamp; vec3 lens{0, 0.075, 0.13}; };
inline BaguetteCamera baguetteCamera() {
  BaguetteCamera q; q.node = group(); auto b = bread(0); b->scl = {1.5, 1.7, 1.7}; q.node->add(b); auto ring = cylinderGeo(0.052, 0.056, 0.07, 28), eye = cylinderGeo(0.038, 0.038, 0.074, 28); ring->rotateX(PI / 2); eye->rotateX(PI / 2);
  q.node->add(mesh(ring, flatMat("#26262e", 0.4), {0, 0.075, 0.09}), mesh(eye, surf("#1d3f74", {.pattern = Pat::None, .rough = 0.1, .local = true, .env = 0.7}), {0, 0.075, 0.092})); q.node->add(mesh(sphereGeo(0.011, 10, 8), flatMat("#e8f2ff"), {-0.013, 0.09, 0.128}));
  q.lamp = uniqueMat("#ff3020", {.pattern = Pat::None, .emit = 1}); q.node->add(mesh(sphereGeo(0.014, 12, 8), q.lamp, {0.095, 0.1, 0.07})); return q;
}
/** prop.flour_bag: paper sack, 0.42 m tall, bottom at y = 0. */
inline N flourBag() {
  auto g = group(); auto t = tex(256, 320, [](Canvas& c) { c.fillStyle("#efe2c4"); c.fillRect(0, 0, 256, 320); c.fillStyle("#c0392b"); c.fillRect(0, 84, 256, 96); c.textAlign("center"); c.fillStyle("#fff7e4"); c.font("ArchivoBlack-Regular", 58); c.fillText("FLOUR", 128, 152); c.fillStyle("#5b4630"); c.font("BarlowCondensed-ExtraBold", 38); c.fillText("EXTRA FINE", 128, 232); c.fillText("5 KG", 128, 276); });
  g->add(box({0.3, 0.4, 0.18}, {0, 0.2, 0}, flatMat("#efe2c4"), {.r = 0.03}), box({0.26, 0.05, 0.1}, {0, 0.415, 0}, flatMat("#ddcba4"), {.r = 0.015})); g->add(decal(t, 0.27, 0.34, {0, 0.2, 0.0915}, {.local = true})); return g;
}
/** prop.paper_stack: a neat pile with a big stamp on the top sheet. Lies flat, readable from +z. */
inline N paperStack(const std::string& head, const std::string& stamp, int sheets = 14) {
  auto g = group(); rng r(3); for (int i = 0; i < sheets; i++) g->add(box({0.42, 0.007, 0.56}, {(r() - 0.5) * 0.02, 0.004 + i * 0.008, (r() - 0.5) * 0.02}, flatMat(i % 3 ? "#f4f0e4" : "#e2dccb"), {.rot = {0, (r() - 0.5) * 0.08, 0}}));
  auto t = tex(540, 720, [=](Canvas& c) { c.fillStyle("#fbf8ee"); c.fillRect(0, 0, 540, 720); c.textAlign("center"); c.fillStyle("#2a3350"); c.font("ArchivoBlack-Regular", 76); c.fillText(head, 270, 100); c.fillRect(40, 124, 460, 8);
    rng q(8); for (int i = 0; i < 11; i++) { c.fillStyle("#aab0c0"); c.fillRect(44, 170 + i * 46, 150 + q() * 130, 12); c.fillStyle("#38497c"); c.fillRect(400, 168 + i * 46, 50 + q() * 46, 16); }
    c.save(); c.translate(270, 470); c.rotate(-0.24); c.strokeStyle("#c8281e"); c.lineWidth(14); c.beginPath(); c.roundRect(-210, -78, 420, 150, 20); c.stroke(); c.fillStyle("#c8281e"); c.font("Anton-Regular", 112); c.fillText(stamp, 0, 42); c.restore(); });
  g->add(decal(t, 0.41, 0.55, {0, 0.004 + sheets * 0.008, 0}, {.rot = {-PI / 2, 0, 0}, .local = true})); return g;
}
/** prop.notepad: small spiral pad, page to +z. */
inline N notepad() {
  auto t = tex(200, 280, [](Canvas& c) { c.fillStyle("#fff8dc"); c.fillRect(0, 0, 200, 280); c.font("ArchivoNarrow-Bold", 32); c.fillStyle("#27406f"); const char* l[] = {"door: fixed", "oven: fixed", "taxes: done", "suspect:", "  helpful??"}; for (int i = 0; i < 5; i++) { c.fillText(l[i], 18, 66 + i * 46); c.fillStyle("#b9c6dd"); c.fillRect(12, 74 + i * 46, 176, 3); c.fillStyle("#27406f"); } });
  auto g = group(); g->add(box({0.2, 0.28, 0.02}, {0, 0, 0}, flatMat("#2b2f3d"), {.r = 0.006}), decal(t, 0.186, 0.262, {0, -0.004, 0.0115}, {.local = true})); for (int i = 0; i < 6; i++) g->add(mesh(torusGeo(0.013, 0.004, 6, 12), steel(), {-0.075 + i * 0.03, 0.14, 0}, euler(0, PI / 2, 0))); return g;
}
/** prop.photo_print: an instant photo, 0.36 x 0.42 m, of any character in any pose. Faces +z. */
inline N photoPrint(const std::string& person, const Key& state, const std::function<void(Canvas&)>& back, const std::function<void(Canvas&)>& front = {}) {
  auto t = tex(1080, 1260, [&](Canvas& c) { c.fillStyle("#fbf7ec"); c.fillRect(0, 0, 1080, 1260); c.save(); c.beginPath(); c.rect(60, 60, 960, 960); c.clip(); back(c); FaceLight l; drawPerson(c, person, state, 520, 1230, 1.6, false, l); if (front) front(c);
    auto v = c.createRadialGradient(540, 520, 330, 540, 540, 760); v.addColorStop(0, "rgba(10,10,40,0)").addColorStop(1, "rgba(10,10,40,.6)"); c.fillStyle(v); c.fillRect(60, 60, 960, 960); c.restore();
    c.font("ArchivoNarrow-Bold", 78); c.textAlign("center"); c.fillStyle("#3a3440"); c.fillText("02:00  CAM BAGUETTE", 540, 1160); });
  auto g = group(); g->add(box({0.37, 0.43, 0.008}, {0, 0, 0}, flatMat("#efe9da"), {.r = 0.003}), decal(t, 0.36, 0.42, {0, 0, 0.0055}, {.rough = 1, .local = true})); return g;
}
/** prop.wall_clock: 0.6 m, faces +z, shows any time. */
inline N wallClock(double hour, double minute) {
  auto t = tex(512, 512, [=](Canvas& c) { c.clear(); ell(c, 256, 256, 236, 236, 0, bothInk(Rgba("#fbf4e2"), Rgba("#2b2530"), 30)); for (int i = 0; i < 12; i++) { double a = i * PI / 6; line(c, {{256 + std::sin(a) * 170, 256 - std::cos(a) * 170}, {256 + std::sin(a) * 202, 256 - std::cos(a) * 202}}, Rgba("#2b2530"), i % 3 ? 10 : 22, false); }
    double m = minute * PI / 30, h = (hour + minute / 60) * PI / 6; line(c, {{256, 256}, {256 + std::sin(m) * 158, 256 - std::cos(m) * 158}}, Rgba("#2b2530"), 14, false); line(c, {{256, 256}, {256 + std::sin(h) * 104, 256 - std::cos(h) * 104}}, Rgba("#c8372c"), 22, false); ell(c, 256, 256, 18, 18, 0, fillInk(Rgba("#2b2530"))); });
  auto g = group(); auto d = cylinderGeo(0.31, 0.31, 0.06, 40); d->rotateX(PI / 2); g->add(mesh(d, flatMat("#2b2530"), {0, 0, 0.03}), decal(t, 0.62, 0.62, {0, 0, 0.062})); return g;
}
/** prop.police_car: a sedan with doors marked and a light bar. Call blink(t) every frame; it also returns the colours for w->lamps. */
struct PoliceCar { std::shared_ptr<Car> car; Mat red, blue; void blink(double t, World& w) const { const bool a = std::fmod(t * 3.2, 1.0) < 0.5; red->s.emit = a ? 3.2 : 0.15; blue->s.emit = a ? 0.15 : 3.2; vec3 p = car->node->pos; w.lamps = {{p + vec3{-0.1, 2.0, 0.5}, a ? hex("#ff4030") : hex("#3a6cff"), 1.6, 7}}; } };
inline PoliceCar policeCar() {
  PoliceCar q; q.car = car({.type = "sedan", .col = "#eef0f4", .plate = "TOWN 01", .cabin = true}); q.red = uniqueMat("#ff3626", {.pattern = Pat::None, .emit = 0.2}); q.blue = uniqueMat("#2f66ff", {.pattern = Pat::None, .emit = 0.2}); const double h = q.car->height;
  q.car->body->add(box({0.26, 0.05, 1.1}, {-0.2, h + 0.02, 0}, flatMat("#22242c"), {.r = 0.01}), box({0.22, 0.13, 0.46}, {-0.2, h + 0.1, -0.28}, q.red, {.r = 0.03}), box({0.22, 0.13, 0.46}, {-0.2, h + 0.1, 0.28}, q.blue, {.r = 0.03}));
  auto t = tex(512, 128, [](Canvas& c) { c.clear(); c.fillStyle("#1d3f8f"); c.fillRect(0, 22, 512, 84); c.fillStyle("#ffffff"); c.textAlign("center"); c.font("ArchivoBlack-Regular", 84); c.letterSpacing(14); c.fillText("POLICE", 262, 95); }); for (double s : {-1., 1.}) q.car->body->add(decal(t, 1.7, 0.42, {-0.12, 0.66, s * (q.car->width / 2 + 0.03)}, {.rot = {0, s > 0 ? 0 : PI, 0}, .local = true})); return q;
}
}  // namespace lib
