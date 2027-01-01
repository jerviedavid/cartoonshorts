// effect.stage2d: pure 2D shots. Each shot is one 1080x1920 drawing, redrawn every frame on the engine's canvas and
// shown as a flat full-screen card (no lighting, ink pass, fog or perspective touches it). Figures are the engine's own
// drawn people via drawPerson(), so every character in the library works here.
#pragma once
#include "kit.h"

namespace lib {
using namespace rk;

using Draw2D = std::function<void(Canvas&, double)>;

inline std::shared_ptr<World> flatShot(Draw2D draw) {
  Look l = look("day");
  l.sun = {"#ffffff", 0}; l.vig = 0; l.ink = 0; l.ao = 0; l.lift = 0; l.bloom = 0; l.soft = 0; l.expo = 1; l.sat = 1; l.clouds = 0; l.haze = 0; l.fogNear = 1000; l.fogFar = 2000;
  auto w = std::make_shared<World>(l);
  auto t = std::make_shared<Texture>(1080, 1920); t->mips = false;
  auto m = uniqueMat("#ffffff", {.pattern = Pat::None, .map = t, .blend = Blend::Card, .unlit = true, .fog = false});
  auto q = mesh(planeGeo(1.125, 2), m); q->cast = q->receive = false; w->add(q);
  w->camera = [](double, Camera& c) { c.pos = {0, 0, 1}; c.lookAt({0, 0, 0}); c.fov = 90; };
  w->tick([t, draw](double time, World&) { Canvas& c = t->c; c.setTransform(1, 0, 0, 1, 0, 0); c.save(); c.clear(); draw(c, time); c.restore(); t->dirty = true; });
  return w;
}

// ------------------------------------------------------------------ timing
inline double ease(double t, double a, double b) { return smoothstep(a, b, t); }                     // 0 before a, 1 after b
inline double outBack(double t, double a, double d = 0.35) { const double u = clamp((t - a) / d) - 1; return t < a ? 0 : 1 + u * u * (2.7 * u + 1.7); }
inline double jolt(double t, double hit, double k) { return t < hit ? 0 : k * std::sin(44 * (t - hit)) * std::exp(-7 * (t - hit)); }
inline double rnd(int i) { const double v = std::sin(i * 127.1 + 311.7) * 43758.5453; return v - std::floor(v); }

// ------------------------------------------------------------------ 2D camera
struct View2D { double x = 540, y = 960, z = 1; };
/** Look at point (x, y) of the drawing with zoom z. Call inside save()/restore(). */
inline void view(Canvas& c, View2D v) { c.translate(540, 960); c.scale(v.z, v.z); c.translate(-v.x, -v.y); }
/** A move from a to b between t0 and t1, then a slow creep so the picture never freezes. */
inline View2D move2d(double t, View2D a, View2D b, double t0, double t1, double creep = 0.012) {
  const double k = ease(t, t0, t1); const double z = lerp(a.z, b.z, k) * (1 + creep * t); return {lerp(a.x, b.x, k), lerp(a.y, b.y, k), z};
}

// ------------------------------------------------------------------ people
struct Figure2D {
  std::string who; double x = 540, y = 1600, s = 1;   // feet on the ground; s = 1 makes the head about 200 px wide
  std::string face = "content", pose = "relaxed"; vec2 gaze{0, 0}; double yaw = 0, tilt = 0, lean = 0, pitch = 0;
  std::optional<vec2> handL, handR; std::vector<double> blinks; std::string mouth = ""; bool shadow = true; double breath = 1;
};
/** Draws one person with a soft floor shadow, breathing and blinks. */
inline void figure2d(Canvas& c, double t, const Figure2D& f) {
  if (f.shadow) ell(c, f.x, f.y + 6 * f.s, 150 * f.s, 30 * f.s, 0, fillInk("rgba(10,14,30,.32)"));
  Key k; k.face = f.face; k.pose = f.pose; k.gaze = f.gaze; k.yaw = f.yaw; k.tilt = f.tilt + 0.8 * std::sin(t * 2.1 + f.x) * f.breath; k.lean = f.lean; k.pitch = f.pitch;
  if (f.handL) k.handL = f.handL; if (f.handR) k.handR = f.handR; if (!f.mouth.empty()) k.mouth = f.mouth;
  for (double b : f.blinks) if (t >= b && t < b + 0.11) k.eyes = "closed";
  const double br = std::sin(t * 2.4 + f.x * 0.01) * f.breath;
  c.save(); c.translate(f.x, f.y); c.scale(1, 1 + 0.006 * br); drawPerson(c, f.who, k, 0, 0, f.s, false, FaceLight{}, 140); c.restore();
}

// ------------------------------------------------------------------ type
inline void words(Canvas& c, const std::string& s, double x, double y, double size, Paint fill, double outline = 0, Paint ink = "#10131f", const char* font = "Anton-Regular", const char* align = "center") {
  c.save(); c.font(font, size); c.textAlign(align); c.textBaseline("middle"); c.lineJoin("round");
  if (outline > 0) { c.strokeStyle(ink); c.lineWidth(outline); c.strokeText(s, x, y); }
  c.fillStyle(fill); c.fillText(s, x, y); c.restore();
}
/** A labelled plate centred on (x, y). scale lets it pop in. Returns its width. */
inline double plate(Canvas& c, const std::string& s, double x, double y, double size, Rgba bg, Rgba fg, double scale = 1, const char* font = "BarlowCondensed-ExtraBold") {
  if (scale <= 0.01) return 0;
  c.save(); c.translate(x, y); c.scale(scale, scale); c.font(font, size); const double w = c.measureText(s) + size * 0.9, h = size * 1.28;
  c.fillStyle("rgba(8,10,20,.35)"); c.beginPath(); c.roundRect(-w / 2 + 7, -h / 2 + 9, w, h, 14); c.fill();
  c.fillStyle(bg); c.beginPath(); c.roundRect(-w / 2, -h / 2, w, h, 14); c.fill(); c.strokeStyle("#10131f"); c.lineWidth(5); c.stroke();
  words(c, s, 0, size * 0.04, size, fg, 0, "#000", font); c.restore(); return w;
}
inline void reconstructionTag(Canvas& c) { plate(c, "ANIMATED RECONSTRUCTION", 540, 118, 42, Rgba("#10131f"), Rgba("#ffffff")); }
inline void sourceTag(Canvas& c, const std::string& s, double y = 196) { plate(c, s, 540, y, 34, Rgba("#f4ead2"), Rgba("#26231c")); }

// ------------------------------------------------------------------ light and air
inline void backdrop(Canvas& c, Rgba top, Rgba bottom, double y0 = 0, double y1 = 1920) {
  auto g = c.createLinearGradient(0, y0, 0, y1); g.addColorStop(0, top).addColorStop(1, bottom); c.fillStyle(g); c.fillRect(-200, -200, 1480, 2320);
}
inline void glow(Canvas& c, double x, double y, double r, Rgba col, double a) {
  auto g = c.createRadialGradient(x, y, 0, x, y, r); g.addColorStop(0, rgba(col, a)).addColorStop(1, rgba(col, 0)); c.fillStyle(g); c.fillRect(x - r, y - r, 2 * r, 2 * r);
}
/** Slow drifting specks: dust, sparks or paper flecks. Keeps every frame alive. */
inline void motes(Canvas& c, double t, int n, Rgba col, double speed = 18, double size = 4) {
  for (int i = 0; i < n; i++) {
    const double x = std::fmod(rnd(i) * 1180 + t * speed * (0.5 + rnd(i + 7)), 1180) - 50, y = std::fmod(rnd(i + 3) * 1920 - t * speed * 0.6 * rnd(i + 11) + 1920, 1920);
    ell(c, x, y, size * (0.4 + rnd(i + 5)), size * (0.4 + rnd(i + 5)), 0, fillInk(rgba(col, 0.25 + 0.4 * rnd(i + 9))));
  }
}
/** A rolling column of cartoon smoke rising from (x, y). age = seconds since it started. */
inline void smoke(Canvas& c, double x, double y, double age, double size, Rgba col, int seed = 0) {
  if (age <= 0) return;
  for (int i = 0; i < 16; i++) {
    const double born = i * 0.09, a = age - born; if (a <= 0) continue;
    const double k = clamp(a / 2.6), r = size * (0.35 + 0.9 * std::sqrt(k)) * (0.8 + 0.4 * rnd(i + seed));
    const double px = x + (rnd(i + seed + 1) - 0.5) * size * 1.4 * k + 30 * k * k, py = y - size * 3.2 * std::sqrt(k) * (0.6 + 0.5 * rnd(i + seed + 2));
    ell(c, px, py, r, r * 0.86, 0, bothInk(rgba(mixHex(col, "#9aa0b4", 0.3 * k), 1 - 0.5 * k), rgba("#1b1c2a", 0.55 * (1 - k)), 5));
  }
}
inline void fadeIn(Canvas& c, double t, double d = 0.25, const char* col = "#000000") {
  if (t < d) { c.save(); c.globalAlpha(1 - t / d); c.fillStyle(col); c.fillRect(0, 0, 1080, 1920); c.restore(); }
}
inline void vignette(Canvas& c, double a = 0.35) {
  auto g = c.createRadialGradient(540, 960, 600, 540, 960, 1250); g.addColorStop(0, Rgba(0, 0, 0, 0)).addColorStop(1, Rgba(0, 0, 0, (float)a)); c.fillStyle(g); c.fillRect(0, 0, 1080, 1920);
}
}  // namespace lib
