// prop.flat_flags: waving 2D flags of Cuba and the United States, with an optional pole.
#pragma once
#include "../effects/stage2d.h"

namespace lib {
inline constexpr const char* LINE2D = "#1b2033";

inline void star2d(Canvas& c, double x, double y, double r, Rgba col, double rot = -PI / 2) {
  c.beginPath();
  for (int i = 0; i < 10; i++) { const double a = rot + i * PI / 5, q = i % 2 ? r * 0.42 : r; i ? c.lineTo(x + std::cos(a) * q, y + std::sin(a) * q) : c.moveTo(x + std::cos(a) * q, y + std::sin(a) * q); }
  c.closePath(); c.fillStyle(col); c.fill();
}
/** Flag with its hoist at (x, y) top-left. cuba = false draws the US flag. amp = wave height. */
inline void flag(Canvas& c, double t, double x, double y, double w, double h, bool cuba, double amp = 18, double phase = 0) {
  auto wave = [&](double u) { return amp * u * std::sin(u * 8.0 - t * 5.2 + phase); };
  auto band = [&](double v0, double v1, double u0, double u1, Rgba col) {
    c.beginPath();
    for (int i = 0; i <= 24; i++) { const double u = u0 + (u1 - u0) * i / 24.; i ? c.lineTo(x + w * u, y + h * v0 + wave(u)) : c.moveTo(x + w * u, y + h * v0 + wave(u)); }
    for (int i = 24; i >= 0; i--) { const double u = u0 + (u1 - u0) * i / 24.; c.lineTo(x + w * u, y + h * v1 + wave(u)); }
    c.closePath(); c.fillStyle(col); c.fill();
  };
  const int n = cuba ? 5 : 13;
  for (int i = 0; i < n; i++) band(i / (double)n, (i + 1) / (double)n + 0.004, 0, 1, cuba ? Rgba(i % 2 ? "#f6f4ee" : "#1f4a9c") : Rgba(i % 2 ? "#f6f4ee" : "#c22a36"));
  if (cuba) {
    c.beginPath(); c.moveTo(x, y); c.lineTo(x + w * 0.44, y + h * 0.5 + wave(0.44)); c.lineTo(x, y + h); c.closePath(); c.fillStyle("#d0262f"); c.fill();
    star2d(c, x + w * 0.15, y + h * 0.5 + wave(0.15), h * 0.13, "#ffffff");
  } else {
    band(0, 7 / 13., 0, 0.42, "#243a73");
    for (int r = 0; r < 4; r++) for (int k = 0; k < 5; k++) { const double u = 0.045 + k * 0.08; star2d(c, x + w * u, y + h * (0.07 + r * 0.13) + wave(u), h * 0.028, "#ffffff"); }
  }
  c.beginPath();
  for (int i = 0; i <= 24; i++) { const double u = i / 24.; i ? c.lineTo(x + w * u, y + wave(u)) : c.moveTo(x, y); }
  for (int i = 24; i >= 0; i--) { const double u = i / 24.; c.lineTo(x + w * u, y + h + wave(u)); }
  c.closePath(); c.strokeStyle(LINE2D); c.lineWidth(5); c.lineJoin("round"); c.stroke();
}
inline void flagPole(Canvas& c, double x, double top, double bottom) {
  line(c, {{x, top}, {x, bottom}}, LINE2D, 18, false); line(c, {{x, top}, {x, bottom}}, "#cfc6ae", 9, false);
  ell(c, x, top - 8, 15, 15, 0, bothInk("#e8c25a", LINE2D, 5));
}
}  // namespace lib
