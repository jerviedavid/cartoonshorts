// Effects that several stories need. All are pure functions of the time, so any frame can be drawn alone.
#pragma once
#include "kit.h"

namespace lib {
using namespace rk;
/** fx.zzz: letters that rise from a sleeper, one every 0.7 s. `at(t)` is the place they start from; the tick is hooked up here. */
inline void zzz(World& w, std::function<vec3(double)> at, double size = 0.2, vec3 drift = {0.34, 0.7, 0}) {
  static Tex z = tex(256, 256, [](Canvas& c) { c.clear(); c.font("ArchivoBlack-Regular", 230); c.textAlign("center"); c.lineJoin("round"); c.lineWidth(36); c.strokeStyle("#1d2348"); c.strokeText("Z", 128, 210); c.fillStyle("#ffffff"); c.fillText("Z", 128, 210); });
  for (int i = 0; i < 3; i++) {
    auto m = uniqueMat("#ffffff", {.pattern = Pat::None, .side = Side::Double, .map = z, .blend = Blend::Alpha, .depthWrite = false, .unlit = true, .fog = false}); auto n = mesh(planeGeo(1, 1), m); n->cast = n->receive = false; n->order = 8; n->dynamic = true; w.add(n);
    w.lateTick([=](double t, World& q) { double u = std::fmod((t + 2.1) / 2.1 + i / 3.0, 1.0); m->s.opacity = smoothstep(0, 0.12, u) * (1 - smoothstep(0.75, 1, u)); double s = size * (0.45 + 0.75 * u); n->scl = {s, s, s}; n->pos = at(t) + q.cam.rot * vec3{drift.x * u + 0.05 * std::sin(u * 9), drift.y * u, 0.1}; n->rot = q.cam.rot * quat::axis({0, 0, 1}, 0.25 * std::sin(u * 6 + i)); });
  }
}
/** fx.puffs: soft balls of flour, dust or steam. Each starts at `from` + noise, flies with v, slows down, grows and fades. */
struct PuffOpt { vec3 from; vec3 v{0, 1, 0}; double spread = 0.5, start = 0, every = 0.05, life = 1.1, size = 0.22; int count = 20; std::string col = "#fffaf0"; double gravity = -0.5; int seed = 1; double solid = 0.85; };
inline void puffs(World& w, PuffOpt o) {
  static Tex soft = tex(128, 128, [](Canvas& c) { c.clear(); auto g = c.createRadialGradient(64, 64, 6, 64, 64, 62); g.addColorStop(0, "rgba(255,255,255,1)").addColorStop(0.62, "rgba(255,255,255,.85)").addColorStop(1, "rgba(255,255,255,0)"); c.fillStyle(g); c.fillRect(0, 0, 128, 128); }); rng r(o.seed * 17 + 3);
  for (int i = 0; i < o.count; i++) {
    vec3 a = o.from + vec3{r() - 0.5, r() - 0.5, r() - 0.5} * (o.spread * 0.4), v = o.v + vec3{r() - 0.5, (r() - 0.5) * 0.6, r() - 0.5} * (o.spread * 2.4); double s = o.size * (0.6 + 0.8 * r()), t0 = o.start + i * o.every;
    auto m = uniqueMat(o.col, {.pattern = Pat::None, .emit = 0.45, .side = Side::Double, .map = soft, .opacity = 0, .blend = Blend::Alpha, .depthWrite = false}); auto n = mesh(planeGeo(1, 1), m); n->cast = n->receive = false; n->order = 7; n->dynamic = true; w.add(n);
    w.lateTick([=](double t, World& q) { double u = (t - t0) / o.life; n->visible = u > 0 && u < 1; if (!n->visible) return; double d = (1 - std::exp(-2.2 * u)) / 2.2 * o.life * 2; n->pos = a + v * d + vec3{0, o.gravity * u * u * o.life, 0}; double k = s * (0.5 + 1.3 * u); n->scl = {k, k, k}; n->rot = q.cam.rot; m->s.opacity = o.solid * smoothstep(0, 0.08, u) * (1 - smoothstep(0.35, 1, u)); });
  }
}
/** effect.screen_label: words that stay on the screen, whatever the camera does. at: height of the middle, 0 = top, 1 = bottom. wide: share of the picture. box: colour behind it, empty = outlined letters. */
struct LabelOpt { double at = 0.09, wide = 0.6, from = 0, to = 1e9; std::string col = "#ffffff", box = "rgba(18,22,36,.82)", font = "BarlowCondensed-ExtraBold"; bool pop = false; };
inline void screenLabel(World& w, const std::vector<std::string>& lines, LabelOpt o = {}) {
  const int W = 1080, L = 190, H = L * (int)lines.size() + 40; auto t = tex(W, H, [&](Canvas& c) { c.clear(); if (!o.box.empty()) { c.fillStyle(o.box); c.beginPath(); c.roundRect(6, 6, W - 12, H - 12, 34); c.fill(); } c.textAlign("center"); double size = 170; for (auto& l : lines) { c.font(o.font, 170); size = std::min(size, 170 * (W - 110) / std::max(1.0, c.measureText(l))); } c.font(o.font, size); c.lineJoin("round"); for (size_t i = 0; i < lines.size(); i++) { const double y = 20 + L * (i + 0.5) + size * 0.35; if (o.box.empty()) { c.strokeStyle("#141826"); c.lineWidth(34); c.strokeText(lines[i], W / 2, y); } c.fillStyle(o.col); c.fillText(lines[i], W / 2, y); } });
  auto m = uniqueMat("#ffffff", {.pattern = Pat::None, .map = t, .blend = Blend::Alpha, .depthWrite = false, .unlit = true, .fog = false}); m->col = color{1.9, 1.9, 1.9}; auto n = mesh(planeGeo(1, H / double(W)), m); n->cast = n->receive = false; n->order = 30; n->dynamic = true; w.add(n);
  w.lateTick([=](double s, World& q) { n->visible = s >= o.from && s < o.to; if (!n->visible) return; const double d = 0.2, tall = 2 * d * std::tan(rad(q.cam.fov) / 2), wide = tall * 9 / 16, k = o.pop ? 1 + 0.35 * std::exp(-14 * (s - o.from)) * std::cos(20 * (s - o.from)) : 1; m->s.opacity = o.from > 0 ? clamp((s - o.from) / 0.08) : 1; n->pos = q.cam.pos + q.cam.rot * vec3{0, (0.5 - o.at) * tall, -d}; n->rot = q.cam.rot; n->scl = vec3{1, 1, 1} * (wide * o.wide * k); });
}
/** fx.flash: one full frame of white and four that die away. */
inline double flashAt(double t, double at) { static const double left[] = {1, 0.72, 0.42, 0.2, 0.08}; int n = (int)std::floor((t - at) * 30 + 1e-6); return t < at || n > 4 ? 0 : left[n]; }
/** fx.footprints: bare feet along a line of points. heading per step comes from the line. shown(t) = how many are there (all by default). */
inline N footprints(const std::vector<vec3>& path, double step = 0.36, const std::string& col = "rgba(122,78,58,.92)") {
  auto t = tex(160, 320, [&](Canvas& c) { c.clear(); Rgba k(col); curve(c, {{52, 120}, {88, 104}, {120, 130}, {116, 190}, {104, 250}, {92, 300}, {62, 300}, {54, 250}, {62, 190}}); paint(c, fillInk(k)); ell(c, 58, 78, 21, 27, 0, fillInk(k)); double x[] = {90, 111, 128, 141}, y[] = {66, 74, 88, 105}, r[] = {13, 11.5, 10, 9}; for (int i = 0; i < 4; i++) ell(c, x[i], y[i], r[i], r[i] * 1.2, 0, fillInk(k)); });
  auto g = group(); double left = step * 0.4; int n = 0; for (size_t i = 1; i < path.size(); i++) { vec3 d = path[i] - path[i - 1]; double L = length(d); if (L < 1e-6) continue; vec3 f = d * (1 / L), s = normalize(cross({0, 1, 0}, f)); double a = std::atan2(-f.x, -f.z); for (double u = left; u < L; u += step, n++) { bool r = n % 2; vec3 p = path[i - 1] + f * u + s * (r ? -0.12 : 0.12); auto m = decal(t, 0.21, 0.4, {0, 0, 0}, {.rot = {-PI / 2, 0, 0}, .offset = -4}); if (!r) m->scl = {-1, 1, 1}; m->mat = surf("#ffffff", {.pattern = Pat::None, .side = Side::Double, .map = t, .blend = Blend::Alpha, .depthWrite = false, .offset = -4}); m->order = 2; auto h = group({m}); h->pos = p + vec3{0, 0.006, 0}; h->rot = quat::axis({0, 1, 0}, a); g->add(h); left = u + step - L; } }
  return g;
}
}  // namespace lib
