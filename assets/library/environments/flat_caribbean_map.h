// environment.flat_caribbean_map: a stylised 2D map of Florida, Cuba and their neighbours (equirectangular, north up).
// Outlines are simplified by hand for illustration; not for navigation or boundary claims.
#pragma once
#include "../effects/stage2d.h"

namespace lib {
/** Map coordinates -> drawing pixels. centre (lon0, lat0) lands on (cx, cy); k = pixels per degree of latitude. */
struct MapProj { double lon0 = -81, lat0 = 23.5, k = 110, cx = 540, cy = 900;
  vec2 at(double lon, double lat) const { return {cx + (lon - lon0) * 0.92 * k, cy - (lat - lat0) * k}; } };
inline constexpr double KEY_WEST_LON = -81.80, KEY_WEST_LAT = 24.55, HAVANA_LON = -82.38, HAVANA_LAT = 23.13;

inline const std::vector<std::vector<vec2>>& mapShapes() {
  static const std::vector<std::vector<vec2>> s = {
      // 0 Florida
      {{-87.6, 31.2}, {-87.5, 30.3}, {-86.4, 30.4}, {-85.3, 29.7}, {-84.3, 30.1}, {-83.6, 29.9}, {-82.8, 29.1}, {-82.7, 28.0}, {-82.6, 27.5}, {-82.2, 26.8}, {-81.8, 26.1}, {-81.2, 25.3}, {-80.9, 25.1}, {-80.4, 25.2}, {-80.1, 25.8}, {-80.0, 26.8}, {-80.4, 27.8}, {-80.6, 28.4}, {-81.2, 29.6}, {-81.4, 30.7}, {-81.0, 32.0}, {-87.6, 32.0}},
      // 1 Cuba
      {{-84.95, 21.87}, {-84.40, 22.05}, {-84.05, 22.68}, {-83.20, 22.98}, {-82.40, 23.16}, {-81.50, 23.17}, {-80.60, 23.08}, {-79.70, 22.75}, {-78.65, 22.42}, {-77.55, 21.80}, {-76.55, 21.28}, {-75.70, 21.10}, {-74.90, 20.70}, {-74.13, 20.22}, {-74.90, 19.95}, {-76.00, 19.97}, {-77.72, 19.84}, {-77.20, 20.40}, {-77.95, 20.72}, {-78.55, 21.12}, {-79.40, 21.55}, {-80.40, 22.06}, {-81.30, 22.08}, {-82.00, 22.40}, {-81.75, 22.66}, {-82.80, 22.68}, {-83.55, 22.18}, {-84.35, 21.80}},
      // 2 Isla de la Juventud
      {{-83.15, 21.88}, {-82.62, 21.90}, {-82.55, 21.48}, {-83.05, 21.45}},
      // 3 Jamaica
      {{-78.35, 18.42}, {-77.30, 18.47}, {-76.20, 17.92}, {-77.20, 17.70}, {-78.30, 18.22}},
      // 4 Hispaniola
      {{-74.45, 18.35}, {-72.80, 19.95}, {-71.60, 19.90}, {-69.90, 19.65}, {-68.35, 18.65}, {-69.80, 18.40}, {-71.10, 18.00}, {-72.40, 18.20}},
      // 5 Yucatan
      {{-90.0, 21.3}, {-87.1, 21.55}, {-86.80, 20.90}, {-87.45, 20.00}, {-87.80, 18.20}, {-90.0, 17.5}},
      // 6-9 Bahamas
      {{-78.20, 25.20}, {-77.70, 24.55}, {-78.00, 24.20}, {-78.35, 24.65}},
      {{-78.95, 26.65}, {-77.80, 26.55}, {-78.40, 26.50}},
      {{-77.35, 26.90}, {-77.00, 26.30}, {-77.30, 25.90}, {-77.15, 26.40}},
      {{-76.30, 25.45}, {-76.05, 24.80}, {-76.20, 24.75}, {-76.40, 25.35}},
  };
  return s;
}

inline void mapShape(Canvas& c, const MapProj& m, int i) {
  const auto& s = mapShapes()[i]; c.beginPath();
  for (size_t k = 0; k < s.size(); k++) { const vec2 p = m.at(s[k].x, s[k].y); k ? c.lineTo(p.x, p.y) : c.moveTo(p.x, p.y); }
  c.closePath();
}
/** Sea, grid lines, drifting waves and the land. cubaFill lets a scene light Cuba up. */
inline void caribbeanMap(Canvas& c, double t, const MapProj& m, Rgba cubaFill = "#e9b24f", Rgba usFill = "#7f9fd6") {
  auto g = c.createLinearGradient(0, 0, 0, 1920); g.addColorStop(0, "#1d5f8a").addColorStop(0.6, "#1e7c98").addColorStop(1, "#155a74"); c.fillStyle(g); c.fillRect(-1200, -1200, 3480, 4320);
  c.strokeStyle("rgba(255,255,255,.08)"); c.lineWidth(3);
  for (int lon = -95; lon <= -65; lon += 3) { const vec2 a = m.at(lon, 36), b = m.at(lon, 12); line(c, {{a.x, a.y}, {b.x, b.y}}, "rgba(255,255,255,.08)", 3, false); }
  for (int lat = 12; lat <= 36; lat += 3) { const vec2 a = m.at(-95, lat), b = m.at(-65, lat); line(c, {{a.x, a.y}, {b.x, b.y}}, "rgba(255,255,255,.08)", 3, false); }
  for (int i = 0; i < 70; i++) {
    const double x = std::fmod(rnd(i) * 1500 + t * 22, 1500) - 200, y = rnd(i + 40) * 1920;
    line(c, {{x - 22, y}, {x - 8, y - 7}, {x + 8, y + 1}, {x + 24, y - 6}}, "rgba(220,245,255,.22)", 4);
  }
  const Rgba land[] = {usFill, cubaFill, cubaFill, Rgba("#98b06a"), Rgba("#98b06a"), Rgba("#98b06a"), Rgba("#c7c08a"), Rgba("#c7c08a"), Rgba("#c7c08a"), Rgba("#c7c08a")};
  for (int i = 0; i < 10; i++) {
    c.save(); c.translate(10, 14); mapShape(c, m, i); c.fillStyle("rgba(0,20,40,.35)"); c.fill(); c.restore();
    c.save(); mapShape(c, m, i); c.strokeStyle("rgba(210,240,255,.35)"); c.lineWidth(22); c.lineJoin("round"); c.stroke(); mapShape(c, m, i); c.fillStyle(land[i]); c.fill(); c.strokeStyle("#1b2033"); c.lineWidth(6); c.stroke(); c.restore();
  }
  for (int i = 0; i < 3; i++) { const vec2 p = m.at(-80.55 - i * 0.55, 25.0 - i * 0.2); ell(c, p.x, p.y, 13, 7, -0.35, bothInk(usFill, "#1b2033", 4)); }
}
inline void mapPin(Canvas& c, const MapProj& m, double lon, double lat, double s = 1, Rgba col = "#e0433a") {
  const vec2 p = m.at(lon, lat); if (s <= 0.01) return;
  c.save(); c.translate(p.x, p.y); c.scale(s, s); ell(c, 0, 0, 20, 8, 0, fillInk("rgba(0,0,0,.4)"));
  curve(c, {{0, 0, 1}, {-30, -44}, {-28, -80}, {0, -96}, {28, -80}, {30, -44}}); paint(c, bothInk(col, "#1b2033", 6)); ell(c, 0, -64, 12, 12, 0, fillInk("#fff6e8")); c.restore();
}
}  // namespace lib
