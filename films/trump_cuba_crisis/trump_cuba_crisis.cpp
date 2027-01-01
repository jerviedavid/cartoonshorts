// "TRUMP VS. CUBA: The Crisis That Could Change the Caribbean" — pure 2D documentary Short.
// Every shot is one flat drawing (lib::flatShot). Times inside a shot are seconds from its cut and follow the
// spoken words printed by studio.py time.
#include "../../assets/library/characters/trump_2026.h"
#include "../../assets/library/characters/diaz_canel_2027.h"
#include "../../assets/library/characters/doctor_fern.h"
#include "../../assets/library/environments/flat_caribbean_map.h"
#include "../../assets/library/environments/flat_interiors.h"
#include "../../assets/library/environments/flat_washington.h"
#include "../../assets/library/props/flat_military.h"
#include "../../assets/library/props/flat_objects.h"
using namespace rk;
using namespace lib;

namespace {
const Rgba RED("#d0262f"), DARK("#10131f"), WHITE("#ffffff"), CREAM("#f4ead2"), GOLD("#ffd257");

double pop(double t, double at) { return outBack(t, at, 0.3); }

/** A headline plate that pops in at time `at`. */
void head(Canvas& c, double t, double at, const std::string& s, double y, double size, Rgba bg = "#10131f", Rgba fg = "#ffffff") { plate(c, s, 540, y, size, bg, fg, pop(t, at)); }

/** Runs `fn` on a drawing that is looked at through a 2D camera. */
void cam(Canvas& c, View2D v, const std::function<void()>& fn) { c.save(); view(c, v); fn(); c.restore(); }

void dashes(Canvas& c, vec2 a, vec2 m, vec2 b, double k, double t, Rgba col, double w = 9) {
  Pts p;
  for (int i = 0; i <= 30; i++) { const double u = clamp(k) * i / 30., v = 1 - u; p.push_back({v * v * a.x + 2 * v * u * m.x + u * u * b.x, v * v * a.y + 2 * v * u * m.y + u * u * b.y}); }
  if (k <= 0.02) return;
  c.setLineDash({26, 18}); c.lineDashOffset(-t * 70);
  line(c, p, "#10131f", w + 8); line(c, p, col, w);
  c.setLineDash({}); c.lineDashOffset(0);
}
vec2 arcAt(vec2 a, vec2 m, vec2 b, double u) { const double v = 1 - u; return {v * v * a.x + 2 * v * u * m.x + u * u * b.x, v * v * a.y + 2 * v * u * m.y + u * u * b.y}; }

void rings(Canvas& c, vec2 p, double t, double from, Rgba col, double reach = 220, int n = 3) {
  if (t < from) return;
  for (int i = 0; i < n; i++) { const double k = std::fmod((t - from) * 0.8 + i / (double)n, 1.0); c.beginPath(); c.arc(p.x, p.y, 20 + reach * k, 0, 2 * PI); c.strokeStyle(rgba(col, 0.85 * (1 - k))); c.lineWidth(10 * (1 - k) + 2); c.stroke(); }
}
/** A white information card that pops in; fn draws its picture around (0, 0). */
void card(Canvas& c, double t, double at, double x, double y, double w, double h, const std::string& title, const std::function<void()>& fn) {
  const double s = pop(t, at); if (s <= 0.01) return;
  c.save(); c.translate(x, y); c.scale(s, s);
  c.fillStyle("rgba(0,8,30,.4)"); c.beginPath(); c.roundRect(-w / 2 + 12, -h / 2 + 16, w, h, 24); c.fill();
  c.beginPath(); c.roundRect(-w / 2, -h / 2, w, h, 24); paint(c, bothInk("#f4ead2", "#10131f", 7));
  words(c, title, 0, h / 2 - 46, 50, "#10131f", 0, "#000", "BarlowCondensed-ExtraBold");
  fn(); c.restore();
}
std::vector<double> blinkAt(std::initializer_list<double> t) { return t; }

// ------------------------------------------------------------------ 1-2 hook
std::shared_ptr<World> hookMapShot() {
  return flatShot([](Canvas& c, double t) {
    const MapProj m{-81.4, 23.7, 150, 540, 1000};
    const vec2 kw = m.at(KEY_WEST_LON, KEY_WEST_LAT), hv = m.at(HAVANA_LON, HAVANA_LAT);
    cam(c, move2d(t, {540, 900, 1.06}, {500, 970, 1.34}, 0.2, 2.9), [&] {
      const double hot = ease(t, 2.15, 2.4) * (0.75 + 0.25 * std::sin(t * 12));
      caribbeanMap(c, t, m, mixHex("#e9b24f", "#e8503f", hot));
      const vec2 fl = m.at(-81.3, 26.25), cu = m.at(-79.9, 22.55);
      words(c, "FLORIDA", fl.x, fl.y, 54, WHITE, 10);
      words(c, "CUBA", cu.x, cu.y, 78, WHITE, 12);
      dashes(c, kw, {hv.x - 110, (kw.y + hv.y) / 2}, hv, ease(t, 0.35, 1.25), t, WHITE);
      mapPin(c, m, KEY_WEST_LON, KEY_WEST_LAT, pop(t, 0.3), "#2f6fd6");
      rings(c, hv, t, 2.15, "#ffdf7a", 240);
      mapPin(c, m, HAVANA_LON, HAVANA_LAT, pop(t, 1.15) * 1.15);
      plate(c, "ABOUT 90 MILES", 700, (kw.y + hv.y) / 2 - 6, 56, GOLD, DARK, pop(t, 0.54));
    });
    const double s = lerp(1.09, 1.0, ease(t, 0, 0.25));
    c.save(); c.translate(540, 250); c.scale(s, s);
    words(c, "TRUMP VS. CUBA", 0, 0, 142, WHITE, 26);
    c.restore();
    head(c, t, 0.08, "THE CRISIS IN THE CARIBBEAN", 372, 54, RED);
    motes(c, t, 26, "#d9f3ff", 24, 3);
  });
}

std::shared_ptr<World> hookFaceoffShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 900, 1.0}, {540, 860, 1.07}, 0, 2.1), [&] {
      poly(c, {{-60, -60}, {630, -60}, {450, 1980}, {-60, 1980}}); paint(c, fillInk("#8e2530"));
      poly(c, {{630, -60}, {1140, -60}, {1140, 1980}, {450, 1980}}); paint(c, fillInk("#1d4f86"));
      glow(c, 260, 760, 560, "#ff7b5e", 0.45); glow(c, 820, 760, 560, "#5ac8ff", 0.45);
      flag(c, t, -30, 250, 420, 250, false, 22);
      flag(c, t, 700, 250, 420, 250, true, 22, 2);
      const double slide = 1 - ease(t, 0, 0.3);
      figure2d(c, t, {.who = "trump_2026", .x = 285 - 500 * slide, .y = 1660, .s = 1.55, .face = "stern", .pose = "hipsHands", .gaze = {0.75, 0}, .blinks = blinkAt({1.2})});
      figure2d(c, t, {.who = "diaz_canel_2027", .x = 795 + 500 * slide, .y = 1660, .s = 1.55, .face = "stern", .pose = "hipsHands", .gaze = {-0.75, 0}, .blinks = blinkAt({0.75})});
      Pts bolt; for (int i = 0; i <= 14; i++) bolt.push_back({630 - i * 180 / 14. * (2040 / 1920.) + (i % 2 ? 34 : -34) + 6 * std::sin(t * 30 + i), -60 + i * 2040 / 14., 1});
      line(c, bolt, "#10131f", 34, false); line(c, bolt, GOLD, 18, false); line(c, bolt, "#fff7d6", 6, false);
    });
    plate(c, "TRUMP", 270, 1750, 64, DARK, WHITE, pop(t, 0.2));
    plate(c, "D\u00CDAZ-CANEL", 805, 1750, 64, DARK, WHITE, pop(t, 0.35));
    const double v = pop(t, 0.46);
    if (v > 0.01) { c.save(); c.translate(540, 560); c.scale(v, v); c.rotate(-0.08); ell(c, 0, 0, 104, 104, 0, bothInk(GOLD, DARK, 10)); words(c, "VS", 0, 6, 120, DARK); c.restore(); }
    motes(c, t, 30, "#fff1c4", 40, 3);
    reconstructionTag(c);
  });
}

// ------------------------------------------------------------------ 3-4 the strikes
std::shared_ptr<World> jetsShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 900, 1.08}, {500, 960, 1.14}, 0, 2.5), [&] {
      skyAt(c, t, Hour::Dawn, 1110);
      oldTown(c, t, 1110, Hour::Night, 0.35, 3, 0.55);
      capitolio(c, 330, 1090, 0.62, "#26284a", "#0e1128");
      seaBand(c, t, 1110, 2000, "#6d5a84", "#151c45");
      for (int i = 0; i < 16; i++) line(c, {{760 - 70 * rnd(i) + 10 * std::sin(t * 4 + i), 1132.0 + i * 34}, {800 + 70 * rnd(i + 4) + 10 * std::sin(t * 4 + i), 1132.0 + i * 34}}, Rgba(1, 0.72f, 0.48f, 0.55f - i * 0.03f), 7, false);
      const double k = t / 2.5;
      const struct { double x, y, s, lag; } js[] = {{1150, 500, 1.35, 0}, {1440, 760, 0.85, 0.06}, {1330, 330, 0.6, 0.12}};
      for (const auto& j : js) {
        const double x = j.x - 1050 * (k - j.lag), y = j.y + 150 * (k - j.lag);
        auto g = c.createLinearGradient(x + 200 * j.s, y, x + 900 * j.s, y - 100 * j.s); g.addColorStop(0, "rgba(255,225,200,.65)").addColorStop(1, "rgba(255,225,200,0)");
        c.beginPath(); c.moveTo(x + 190 * j.s, y - 30 * j.s); c.lineTo(x + 900 * j.s, y - 134 * j.s); c.lineTo(x + 900 * j.s, y - 106 * j.s); c.lineTo(x + 190 * j.s, y - 18 * j.s); c.closePath(); c.fillStyle(g); c.fill();
        jet2d(c, t, x, y, j.s, -0.14, "#7d869b");
      }
    });
    head(c, t, 0.2, "BEFORE DAWN", 300, 84);
    head(c, t, 1.32, "MONDAY \u00B7 DEC. 28, 2026", 420, 60, GOLD, DARK);
    motes(c, t, 20, "#ffd9b0", 30, 3);
    reconstructionTag(c);
  });
}

std::shared_ptr<World> strikeShot() {
  return flatShot([](Canvas& c, double t) {
    const double hit = 1.0;
    View2D v = move2d(t, {540, 960, 1.04}, {620, 990, 1.2}, 0, 1.9);
    v.x += jolt(t, hit, 30); v.y += jolt(t, hit + 0.03, 22);
    cam(c, v, [&] {
      skyAt(c, t, Hour::Dawn, 1040);
      oldTown(c, t, 1040, Hour::Dawn, 0.4, 1, 0.8);
      capitolio(c, 250, 1012, 0.85, "#7d6688", "#1b1b38");
      seaBand(c, t, 1040, 2000, "#53638c", "#182452");
      c.beginPath(); c.rect(540, 1090, 600, 96); paint(c, bothInk("#3b3a55", "#10131f", 6));
      harbourCrane(c, 640, 1092, 0.9, "#262a48"); harbourCrane(c, 980, 1092, 1.05, "#262a48");
      patrolShip(c, t, 760, 1212, 0.9);
      const double j = t / 1.0;
      if (t < 1.5) jet2d(c, t, 1180 - 900 * j, 460 - 40 * j, 0.8, 0.06 - 0.25 * ease(t, 0.8, 1.2), "#69728a");
      if (t > hit - 0.5 && t < hit) { const double k = (t - hit + 0.5) / 0.5; missile2d(c, lerp(560, 800, k), lerp(500, 1070, k * k), 0.42, 2.55); }
      smoke(c, 810, 1070, t - hit - 0.15, 88, "#4a4356", 3);
      blast2d(c, 810, 1090, t - hit, 1.15);
      blast2d(c, 930, 1105, t - hit - 0.32, 0.55, 9);
      malecon(c, 1590, "#8f7f86");
      palm(c, t, -30, 1640, 1.15, 1); palm(c, t, 1130, 1700, 1.0, 3);
    });
    if (t >= hit && t < hit + 0.3) { c.fillStyle(Rgba(1, 0.96f, 0.86f, (float)(0.9 * (1 - (t - hit) / 0.3)))); c.fillRect(0, 0, 1080, 1920); }
    head(c, t, 1.33, "U.S. STRIKES HIT HAVANA", 330, 78, RED);
    head(c, t, 1.48, "INCLUDING A NAVAL SHIPYARD", 428, 46);
    motes(c, t, 24, "#ffcf9a", 34, 3);
    reconstructionTag(c); sourceTag(c, "SOURCE: AP, CBS NEWS");
  });
}

// ------------------------------------------------------------------ 5-8 what each side says
std::shared_ptr<World> podiumShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 960, 1.0}, {540, 900, 1.08}, 0, 3.4), [&] {
      pressRoom(c, t);
      flagPole(c, 66, 640, 1580); flag(c, t, 74, 660, 250, 160, false, 16);
      flagPole(c, 1014, 640, 1580); c.save(); c.translate(1006, 0); c.scale(-1, 1); flag(c, t, 0, 660, 250, 160, false, 16, 2); c.restore();
      const bool hit = t >= 1.5;
      figure2d(c, t, {.who = "trump_2026", .x = 540, .y = 1720, .s = 1.75, .face = "stern", .pose = hit ? "point" : "hipsHands", .gaze = {t < 1.79 ? 0 : t < 2.5 ? -0.6 : 0.6, t < 1.79 ? 0 : -0.25}, .tilt = 2 * std::sin(t * 3), .blinks = blinkAt({0.7, 1.45, 3.0}), .shadow = false});
      lectern(c, 540, 1150, 600, "#243562", false);
      words(c, "BRIEFING", 540, 1530, 70, CREAM, 8);
    });
    card(c, t, 1.79, 220, 450, 320, 330, "DRONES", [&] { drone2d(c, t, 0, -40 + 6 * std::sin(t * 5), 0.95, 0.25, "#8f9bb2"); });
    card(c, t, 2.5, 860, 450, 320, 330, "MISSILES", [&] { missile2d(c, 0, -34, 0.8, 0.5 + 0.04 * std::sin(t * 6)); });
    motes(c, t, 18, "#cfe0ff", 20, 3);
    reconstructionTag(c); head(c, t, 0.15, "PRESIDENT TRUMP\u2019S CLAIM", 206, 46, GOLD, DARK);
  });
}

std::shared_ptr<World> claimShot() {
  return flatShot([](Canvas& c, double t) {
    const MapProj m{-80.8, 24.0, 210, 540, 1090};
    cam(c, move2d(t, {520, 960, 1.05}, {560, 900, 1.13}, 0, 1.7), [&] {
      caribbeanMap(c, t, m);
      const vec2 a = m.at(-80.2, 22.5), b = m.at(-80.75, 25.55), mid{a.x + 330, (a.y + b.y) / 2};
      dashes(c, a, mid, b, ease(t, 0, 0.75), t, "#ff5a4f", 14);
      rings(c, b, t, 0.75, "#ff5a4f", 190);
      const vec2 p = arcAt(a, mid, b, ease(t, 0.05, 1.5)), q = arcAt(a, mid, b, std::min(1.0, ease(t, 0.05, 1.5) + 0.04));
      drone2d(c, t, p.x, p.y, 0.62, std::atan2(q.x - p.x, -(q.y - p.y)), "#e6e9f0");
      const vec2 cu = m.at(-81.0, 22.1), fl = m.at(-81.35, 26.2);
      words(c, "CUBA", cu.x, cu.y, 84, WHITE, 12); words(c, "U.S.", fl.x, fl.y, 84, WHITE, 12);
      const double q2 = pop(t, 0.6) * (1 + 0.06 * std::sin(t * 10));
      if (q2 > 0.01) words(c, "?", 240, 830, 330 * q2, GOLD, 24);
    });
    head(c, t, 0.08, "SAID TO THREATEN THE U.S.", 300, 62, RED);
    head(c, t, 0.75, "NO EVIDENCE MADE PUBLIC", 402, 56, CREAM, DARK);
    motes(c, t, 16, "#d9f3ff", 20, 3);
    sourceTag(c, "SOURCE: AP", 130);
  });
}

std::shared_ptr<World> denialShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 960, 1.02}, {540, 920, 1.1}, 0, 2.0), [&] {
      backdrop(c, "#0f3a44", "#1d6b6e"); glow(c, 540, 700, 700, "#8fe0d0", 0.35);
      flag(c, t, 40, 290, 1000, 600, true, 26);
      c.fillStyle("rgba(6,18,30,.24)"); c.fillRect(-100, -100, 1280, 2120);
      figure2d(c, t, {.who = "diaz_canel_2027", .x = 540, .y = 1720, .s = 1.75, .face = t < 0.46 ? "stern" : "angry", .pose = t < 1.2 ? "hipsHands" : "shrug", .gaze = {0.15 * std::sin(t * 4), 0}, .yaw = t < 1.2 ? 0.18 * std::sin((t - 0.46) * 9) * ease(t, 0.46, 0.6) : 0, .blinks = blinkAt({0.4, 1.18}), .shadow = false});
      lectern(c, 540, 1170, 600, "#1f5560", false);
    });
    stamp2d(c, t, 0.46, "CUBA DENIES IT", 540, 420, 112);
    head(c, t, 1.21, "\u201CNO OFFENSIVE WEAPONS\u201D", 1130, 58, CREAM, DARK);
    motes(c, t, 18, "#c9fff1", 20, 3);
    reconstructionTag(c);
  });
}

std::shared_ptr<World> crimeShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 960, 1.0}, {540, 880, 1.12}, 0.4, 4.2), [&] {
      skyAt(c, t, Hour::Day, 1160);
      oldTown(c, t, 1180, Hour::Day, 0, 2, 1.25);
      street(c, 1180);
      palm(c, t, 100, 1200, 1.5, 0); palm(c, t, 1000, 1210, 1.3, 2);
      flagPole(c, 118, 520, 1400); flag(c, t, 128, 540, 300, 190, true, 22);
      figure2d(c, t, {.who = "diaz_canel_2027", .x = 560, .y = 2080, .s = 2.35, .face = t < 2.9 ? "stern" : "angry", .pose = t < 2.9 ? "relaxed" : "point", .gaze = {t < 1.9 ? 0.4 : 0, 0}, .tilt = t < 2.9 ? -2 : 3, .blinks = blinkAt({1.1, 2.86}), .shadow = false});
    });
    plate(c, "MIGUEL D\u00CDAZ-CANEL \u00B7 CUBA\u2019S PRESIDENT", 540, 1150, 46, DARK, WHITE, pop(t, 0.23));
    head(c, t, 2.97, "\u201CAN INTERNATIONAL CRIME\u201D", 330, 70, RED);
    motes(c, t, 14, "#ffffff", 22, 3);
    reconstructionTag(c); sourceTag(c, "QUOTE AS REPORTED BY AP");
  });
}

// ------------------------------------------------------------------ 9-10 the roots
std::shared_ptr<World> embargoShot() {
  return flatShot([](Canvas& c, double t) {
    View2D v = move2d(t, {500, 960, 1.1}, {540, 940, 1.02}, 0, 3.0); v.y += jolt(t, 1.97, 16);
    cam(c, v, [&] {
      skyAt(c, t, Hour::Day, 1040);
      oldTown(c, t, 1050, Hour::Day, 0, 4, 1.2);
      street(c, 1050);
      palm(c, t, 0, 1075, 1.15, 1); palm(c, t, 1095, 1080, 1.2, 4);
      oldCar(c, t, lerp(760, 640, ease(t, 0, 3.8)), 1200, 1.1, "#3fb3ac", t * 2.2);
      const double drop = ease(t, 1.5, 1.85);
      c.save(); c.translate(70, 1050); c.rotate(lerp(-1.25, 0.0, drop * drop));
      c.beginPath(); c.roundRect(0, -30, 520, 60, 14); paint(c, bothInk("#f6f4ee", "#10131f", 7));
      for (int i = 0; i < 6; i++) { poly(c, {{30 + i * 84.0, -27}, {72 + i * 84.0, -27}, {46 + i * 84.0, 27}, {4 + i * 84.0, 27}}); paint(c, fillInk("#d0262f")); }
      c.restore();
      c.beginPath(); c.roundRect(40, 1020, 70, 200, 12); paint(c, bothInk("#5b6275", "#10131f", 7));
    });
    head(c, t, 0.23, "THE ROOTS GO DEEP", 300, 76);
    stamp2d(c, t, 1.85, "U.S. EMBARGO", 540, 800, 118);
    const double k = pop(t, 2.72);
    if (k > 0.01) words(c, "SINCE 1962", 540, 530, 200 * k, GOLD, 30);
    motes(c, t, 16, "#fff3c9", 20, 3);
    sourceTag(c, "SOURCE: CONGRESSIONAL RESEARCH SERVICE", 196);
  });
}

std::shared_ptr<World> oilShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 960, 1.0}, {570, 960, 1.07}, 0, 2.4), [&] {
      backdrop(c, "#2b3a6e", "#f0a868", 0, 960); glow(c, 220, 940, 520, "#ffd08a", 0.7);
      for (int i = 0; i < 4; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 16, 1300) - 110, 520 + rnd(i + 3) * 300, 0.8 + rnd(i + 5), "rgba(112,76,120,.55)");
      seaBand(c, t, 960, 2000, "#3a7c93", "#112f52");
      const double x = lerp(430, 830, t / 2.47);
      for (int i = 0; i < 6; i++) line(c, {{x - 330 - i * 70.0, 1062 + i * 6.0}, {x - 300 - i * 70.0, 1056 + i * 6.0}, {x - 270 - i * 70.0, 1064 + i * 6.0}}, Rgba(1, 1, 1, 0.7f - i * 0.1f), 9);
      c.save(); c.translate(x, 0); c.scale(-1, 1); tanker(c, t, 0, 1050, 0.95); c.restore();
      c.beginPath(); c.rect(-100, 1640, 1280, 400); paint(c, bothInk("#6d5846", "#10131f", 7));
      barrel(c, 180, 1650, 1.2); barrel(c, 370, 1690, 1.05, "#a8442f");
      c.save(); c.translate(860, 1640); c.rotate(PI / 2); barrel(c, -40, 90, 1.05); c.restore();
    });
    gauge(c, 540, 750, 270, lerp(0.92, 0.07, ease(t, 0.33, 2.1)) + (t > 2.1 ? 0.012 * std::sin(t * 40) : 0));
    head(c, t, 0.33, "A SQUEEZE ON CUBA\u2019S OIL", 300, 70, RED);
    head(c, t, 0.89, "U.S. MEASURES SINCE JANUARY 2026", 402, 48, CREAM, DARK);
    motes(c, t, 16, "#ffe0b8", 24, 3);
    sourceTag(c, "SOURCE: CONGRESSIONAL RESEARCH SERVICE");
  });
}

// ------------------------------------------------------------------ 11-14 the people
std::shared_ptr<World> peopleShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 900, 1.16}, {540, 960, 1.0}, 0, 1.6), [&] {
      skyAt(c, t, Hour::Day, 1040);
      oldTown(c, t, 1060, Hour::Day, 0, 0, 1.3);
      street(c, 1060);
      palm(c, t, 40, 1080, 1.4, 2); palm(c, t, 1045, 1085, 1.3, 5);
      figure2d(c, t, {.who = "ivy", .x = 165 + 30 * t, .y = 1490, .s = 1.2, .face = "tired", .pose = "relaxed", .gaze = {0.4, 0}, .blinks = blinkAt({1.3})});
      figure2d(c, t, {.who = "leo", .x = 415 + 18 * t, .y = 1540, .s = 0.95, .face = "content", .pose = "wave", .blinks = blinkAt({0.9})});
      figure2d(c, t, {.who = "gus", .x = 695 - 16 * t, .y = 1495, .s = 1.24, .face = "sad", .pose = "slump", .gaze = {-0.3, 0.3}});
      figure2d(c, t, {.who = "max", .x = 955 - 28 * t, .y = 1510, .s = 1.14, .face = "nervous", .pose = "pockets", .gaze = {-0.5, 0}});
      const double out = ease(t, 0.45, 1.05);
      if (out < 1) {
        figure2d(c, t, {.who = "trump_2026", .x = 250 - 900 * out, .y = 1900, .s = 1.9, .face = "stern", .pose = "hipsHands", .shadow = false});
        figure2d(c, t, {.who = "diaz_canel_2027", .x = 830 + 900 * out, .y = 1900, .s = 1.9, .face = "stern", .pose = "hipsHands", .shadow = false});
      }
    });
    head(c, t, 1.07, "AND THE PEOPLE?", 300, 88, GOLD, DARK);
    motes(c, t, 14, "#ffffff", 20, 3);
  });
}

std::shared_ptr<World> blackoutShot() {
  return flatShot([](Canvas& c, double t) {
    const double power = t < 0.9 ? 1 : t < 1.6 ? (std::sin(t * 47) + std::sin(t * 23) > -0.2 ? 0.85 : 0.12) : 0;
    const bool dark = t >= 1.6;
    cam(c, move2d(t, {540, 960, 1.04}, {540, 1000, 1.16}, 0, 2.5), [&] {
      blackoutRoom(c, t, power);
      figure2d(c, t, {.who = "ivy", .x = 220, .y = 1660, .s = 1.3, .face = dark ? "sad" : t < 0.9 ? "content" : "surprised", .pose = "relaxed", .gaze = {0.5, dark ? 0.5 : t < 0.9 ? 0.0 : -0.8}, .blinks = blinkAt({0.88, 1.58}), .shadow = false});
      figure2d(c, t, {.who = "leo", .x = 880, .y = 1610, .s = 1.1, .face = dark ? "nervous" : t < 0.9 ? "content" : "surprised", .pose = "relaxed", .gaze = {-0.6, dark ? 0.5 : t < 0.9 ? 0.0 : -0.8}, .blinks = blinkAt({1.0, 2.2}), .shadow = false});
      c.fillStyle(Rgba(0.02f, 0.03f, 0.12f, (float)(0.5 * (1 - power)))); c.fillRect(-100, -100, 1280, 2120);
      if (dark) glow(c, 540, 1060, 560, "#ffb866", 0.34 + 0.03 * std::sin(t * 13));
      c.beginPath(); c.rect(360, 1240, 360, 60); paint(c, bothInk(dark ? "#5a3d2e" : "#a8744a", "#10131f", 7));
      for (double x : {390.0, 660.0}) { c.beginPath(); c.rect(x, 1300, 30, 340); paint(c, bothInk(dark ? "#47302a" : "#8a5f40", "#10131f", 6)); }
      if (dark) candle(c, t, 540, 1236, 1.15);
    });
    head(c, t, 0.15, "FAMILIES IN THE DARK", 300, 76);
    head(c, t, 1.96, "SOME OUTAGES LASTED 30+ HOURS", 400, 52, GOLD, DARK);
    motes(c, t, 14, "#ffe2a8", 14, 3);
    sourceTag(c, "SOURCES: AP, UN NEWS");
  });
}

std::shared_ptr<World> pharmacyShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 960, 1.14}, {540, 930, 1.02}, 0, 2.8), [&] {
      pharmacyRoom(c, t);
      figure2d(c, t, {.who = "doctor_fern", .x = 790, .y = 1520, .s = 1.1, .face = "sad", .pose = t < 0.8 ? "relaxed" : "shrug", .gaze = {-0.6, 0}, .yaw = t < 0.8 ? 0.0 : 0.15 * std::sin((t - 0.8) * 7), .blinks = blinkAt({0.75, 2.0}), .shadow = false});
      figure2d(c, t, {.who = "gus", .x = 285, .y = 1520, .s = 1.1, .face = t < 1.4 ? "nervous" : "sad", .pose = "relaxed", .gaze = {0.6, 0.15}, .lean = 3, .blinks = blinkAt({1.35, 2.6}), .shadow = false});
      counter(c, 1170);
    });
    const double k = pop(t, 0.9);
    if (k > 0.01) {
      c.save(); c.translate(540, 590); c.scale(k, k);
      c.beginPath(); c.roundRect(-330, -170, 660, 340, 30); paint(c, bothInk("#f4ead2", "#10131f", 9));
      words(c, std::to_string(int(std::round(76 * ease(t, 0.9, 1.7)))) + "%", 0, -54, 210, RED);
      words(c, "OF ESSENTIAL MEDICINES", 0, 72, 58, DARK, 0, DARK, "BarlowCondensed-ExtraBold");
      words(c, "UNAVAILABLE", 0, 135, 58, DARK, 0, DARK, "BarlowCondensed-ExtraBold");
      c.restore();
    }
    motes(c, t, 12, "#ffffff", 14, 3);
    sourceTag(c, "SOURCE: UN NEWS, DEC. 15, 2026", 130);
  });
}

std::shared_ptr<World> blameShot() {
  return flatShot([](Canvas& c, double t) {
    const double l = ease(t, 1.19, 1.5), r = ease(t, 2.9, 3.2);
    const double swing = 0.05 * std::sin((t - 3.2) * 7) * (t > 3.2 ? std::exp(-(t - 3.2) * 2) : 0);
    cam(c, move2d(t, {540, 940, 1.0}, {540, 960, 1.06}, 0, 4.2), [&] {
      backdrop(c, "#3b2f5c", "#c8775a"); glow(c, 540, 620, 760, "#ffcf8a", 0.4);
      for (int i = 0; i < 12; i++) { const double a = i * PI / 6 + t * 0.07; poly(c, {{540, 560}, {540 + std::cos(a) * 1500, 560 + std::sin(a) * 1500}, {540 + std::cos(a + 0.2) * 1500, 560 + std::sin(a + 0.2) * 1500}}); paint(c, fillInk("rgba(255,236,200,.06)")); }
      balanceScale(c, 540, 600, 300, 1180, -0.15 * l + 0.15 * r + swing, [&](int side, double x, double y) {
        const double at = side < 0 ? 1.19 : 2.9; if (t < at - 0.25) return;
        const double fall = 1 - ease(t, at - 0.25, at); const double yy = y - 380 * fall * fall;
        c.beginPath(); c.roundRect(x - 134, yy - 178, 268, 178, 22); paint(c, bothInk(side < 0 ? "#2f5d8f" : "#a8442f", "#10131f", 8));
        words(c, side < 0 ? "U.S." : "STATE-RUN", x, yy - 120, side < 0 ? 74 : 62, WHITE, 8);
        words(c, side < 0 ? "SANCTIONS" : "ECONOMY", x, yy - 50, 62, WHITE, 8);
      });
      c.beginPath(); c.rect(-100, 1180, 1280, 900); paint(c, bothInk("#4a3550", "#10131f", 7));
      figure2d(c, t, {.who = "ivy", .x = 260, .y = 1985, .s = 0.88, .face = "tired", .gaze = {0, -0.9}, .blinks = blinkAt({1.6})});
      figure2d(c, t, {.who = "leo", .x = 545, .y = 1995, .s = 0.72, .face = "nervous", .gaze = {t < 2.6 ? -0.6 : 0.6, -0.9}, .blinks = blinkAt({2.3})});
      figure2d(c, t, {.who = "gus", .x = 830, .y = 1985, .s = 0.9, .face = "sad", .gaze = {0, -0.9}, .blinks = blinkAt({3.3})});
    });
    head(c, t, 0.09, "WHY IS LIFE SO HARD?", 290, 78);
    head(c, t, 0.66, "ANALYSTS POINT TO BOTH", 392, 52, GOLD, DARK);
    motes(c, t, 18, "#ffe2b0", 18, 3);
    sourceTag(c, "SOURCES: CONGRESSIONAL RESEARCH SERVICE, UN", 130);
  });
}

// ------------------------------------------------------------------ 15 ties cut
std::shared_ptr<World> severedShot() {
  return flatShot([](Canvas& c, double t) {
    const double snap = 1.47;
    View2D v = move2d(t, {540, 900, 1.06}, {540, 940, 1.0}, 0, 3.5); v.x += jolt(t, snap, 22);
    cam(c, v, [&] {
      backdrop(c, "#27356b", "#d98e6a", 0, 1000);
      for (int i = 0; i < 4; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 14, 1300) - 110, 520 + rnd(i + 3) * 200, 0.8 + rnd(i + 5), "rgba(104,72,118,.5)");
      seaBand(c, t, 1000, 2000, "#3f7a94", "#122f55");
      curve(c, {{-100, 1040, 1}, {-100, 900}, {150, 886}, {330, 930}, {420, 1030, 1}}); paint(c, bothInk("#6d8a63", "#10131f", 7));
      curve(c, {{660, 1030, 1}, {740, 935}, {930, 880}, {1180, 900}, {1180, 1040, 1}}); paint(c, bothInk("#c9a064", "#10131f", 7));
      usCapitol(c, 180, 900, 0.62);
      capitolio(c, 900, 900, 0.7);
      palm(c, t, 730, 960, 0.6, 1); palm(c, t, 1050, 930, 0.55, 4);
      flagPole(c, 330, 690, 950); flag(c, t, 338, 700, 150, 95, false, 12);
      flagPole(c, 750, 690, 950); c.save(); c.translate(742, 0); c.scale(-1, 1); flag(c, t, 0, 700, 150, 95, true, 12, 2); c.restore();
      for (double x : {250.0, 830.0}) { line(c, {{x, 940}, {x, 560}}, "#10131f", 44, false); line(c, {{x, 940}, {x, 560}}, "#8a5f40", 30, false); }
      rope(c, t, snap, {250, 580}, {830, 580});
    });
    words(c, "WASHINGTON", 235, 1120, 56, WHITE, 10); words(c, "HAVANA", 870, 1120, 56, WHITE, 10);
    head(c, t, 0.46, "DIPLOMATIC TIES", 290, 86);
    stamp2d(c, t, 2.95, "CUT BY CUBA", 540, 475, 104);
    head(c, t, 3.47, "U.S. DIPLOMATS ORDERED OUT", 1620, 52, CREAM, DARK);
    motes(c, t, 16, "#ffd9c0", 22, 3);
    sourceTag(c, "SOURCE: AP", 150);
  });
}

// ------------------------------------------------------------------ 16-17 the doubts
std::shared_ptr<World> capitolShot() {
  return flatShot([](Canvas& c, double t) {
    View2D v = move2d(t, {540, 900, 1.0}, {540, 960, 1.08}, 0, 3.5); v.y += jolt(t, 2.5, 12);
    cam(c, v, [&] {
      skyAt(c, t, Hour::Day, 960);
      usCapitol(c, 540, 900, 1.28);
      c.beginPath(); c.rect(-100, 900, 1280, 1100); paint(c, bothInk("#5f8a55", "#10131f", 7));
      poly(c, {{440, 900}, {640, 900}, {900, 2000}, {180, 2000}}); paint(c, bothInk("#d8d2c0", "#10131f", 6));
      const double in = outBack(t, 0.35, 0.45);
      document2d(c, 540, 1000 + 700 * (1 - in), 700, 520, "IMMINENT THREAT?", -0.03);
      if (in > 0.9) magnifier(c, 540 + 190 * std::sin(t * 1.8), 1010 + 60 * std::sin(t * 3.6), 105);
    });
    stamp2d(c, t, 2.38, "NONE SEEN", 540, 1040, 150);
    head(c, t, 0.15, "DEMOCRATIC INTELLIGENCE LEADERS", 270, 54);
    head(c, t, 1.61, "SEN. WARNER \u00B7 REP. HIMES", 362, 48, CREAM, DARK);
    motes(c, t, 14, "#ffffff", 20, 3);
    sourceTag(c, "SOURCE: AP", 150);
  });
}

std::shared_ptr<World> ciaShot() {
  return flatShot([](Canvas& c, double t) {
    const MapProj m{-81.2, 24.1, 240, 540, 1000};
    const vec2 from = m.at(-81.3, 22.95), edge = m.at(-81.12, 24.35), shore = m.at(-80.95, 25.12);
    const double radius = from.y - edge.y;
    cam(c, move2d(t, {540, 1040, 1.12}, {540, 940, 1.0}, 0.6, 4.4), [&] {
      caribbeanMap(c, t, m);
      const vec2 cu = m.at(-80.0, 22.0), fl = m.at(-81.35, 26.1);
      words(c, "CUBA", cu.x, cu.y, 90, WHITE, 12); words(c, "U.S. MAINLAND", fl.x, fl.y + 150, 66, WHITE, 11);
      const double r = radius * ease(t, 2.1, 3.3);
      if (r > 2) { c.beginPath(); c.arc(from.x, from.y, r, 0, 2 * PI); c.fillStyle("rgba(255,210,87,.16)"); c.fill(); c.setLineDash({30, 22}); c.lineDashOffset(-t * 50); c.strokeStyle(GOLD); c.lineWidth(10); c.stroke(); c.setLineDash({}); c.lineDashOffset(0); }
      mapPin(c, m, -81.3, 22.95, pop(t, 0.3));
      const double fly = ease(t, 3.2, 4.6), fall = ease(t, 4.6, 5.25);
      const vec2 p{lerp(from.x, edge.x, fly), lerp(from.y - 20, edge.y, fly)};
      dashes(c, from, {(from.x + p.x) / 2, (from.y + p.y) / 2}, p, t > 3.2 ? 1 : 0, t, WHITE, 8);
      if (fall < 1) drone2d(c, t, p.x + 26 * fall, p.y + 70 * fall * fall, 0.62 * (1 - 0.45 * fall), 0.12 + 3.4 * fall, "#e6e9f0");
      else rings(c, {edge.x + 26, edge.y + 70}, t, 5.25, WHITE, 80, 2);
      const double x = pop(t, 4.77);
      if (x > 0.01) { const vec2 q{(edge.x + shore.x) / 2 + 4, (edge.y + shore.y) / 2 - 8}; for (int s : {-1, 1}) { line(c, {{q.x - 58 * x, q.y - 58 * s * x}, {q.x + 58 * x, q.y + 58 * s * x}}, "#10131f", 38, false); line(c, {{q.x - 55 * x, q.y - 55 * s * x}, {q.x + 55 * x, q.y + 55 * s * x}}, RED, 24, false); } }
    });
    head(c, t, 0.27, "TWO U.S. OFFICIALS TOLD CBS", 270, 58, GOLD, DARK);
    head(c, t, 2.1, "CIA: CUBAN-MADE DRONES", 372, 60);
    head(c, t, 3.21, "COULD NOT REACH THE MAINLAND", 466, 52);
    head(c, t, 1.2, "THE CIA DEFENDED THE MISSION", 1610, 46, CREAM, DARK);
    plate(c, "ILLUSTRATION \u00B7 NOT TO SCALE", 540, 1710, 34, DARK, WHITE, pop(t, 1.35));
    motes(c, t, 14, "#d9f3ff", 20, 3);
    sourceTag(c, "SOURCE: CBS NEWS (CNN REPORTED FIRST)", 150);
  });
}

// ------------------------------------------------------------------ 18-19 what next
std::shared_ptr<World> notdoneShot() {
  return flatShot([](Canvas& c, double t) {
    View2D v = move2d(t, {540, 900, 1.0}, {540, 830, 1.14}, 0.75, 1.05); v.x += jolt(t, 1.09, 14);
    const bool talking = t >= 0.9 && t < 1.75;
    cam(c, v, [&] {
      backdrop(c, "#2a0d18", "#8e2530"); glow(c, 540, 760, 760, "#ff6a4a", 0.5);
      for (int i = 0; i < 14; i++) { const double a = i * PI / 7 + t * 0.12; poly(c, {{540, 780}, {540 + std::cos(a) * 1600, 780 + std::sin(a) * 1600}, {540 + std::cos(a + 0.14) * 1600, 780 + std::sin(a + 0.14) * 1600}}); paint(c, fillInk("rgba(255,200,170,.07)")); }
      figure2d(c, t, {.who = "trump_2026", .x = 500, .y = 2120, .s = 2.4, .face = "stern", .pose = t < 0.75 ? "hipsHands" : "point", .gaze = {0, 0}, .tilt = talking ? 3 * std::sin(t * 14) : 0.0, .blinks = blinkAt({0.72}), .mouth = talking ? (std::fmod(t, 0.22) < 0.11 ? "open" : "small") : "", .shadow = false});
    });
    head(c, t, 0.9, "\u201CWE\u2019RE NOT FINISHED.\u201D", 320, 94, GOLD, DARK);
    motes(c, t, 26, "#ffb08a", 44, 3);
    reconstructionTag(c); sourceTag(c, "TRUMP, DEC. 28 \u00B7 AS REPORTED BY AP");
  });
}

std::shared_ptr<World> dialogueShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {500, 960, 1.1}, {550, 950, 1.02}, 0, 3.6), [&] {
      backdrop(c, "#4b6fb0", "#f6c58f", 0, 1060); glow(c, 850, 960, 520, "#ffe0a0", 0.8);
      for (int i = 0; i < 4; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 14, 1300) - 110, 520 + rnd(i + 3) * 260, 0.8 + rnd(i + 5), "rgba(255,238,220,.75)");
      oldTown(c, t, 1070, Hour::Day, 0, 3, 0.75);
      seaBand(c, t, 1070, 1250, "#4e9bb0", "#2c6a8c");
      c.beginPath(); c.rect(-100, 1250, 1280, 800); paint(c, bothInk("#c9a67e", "#10131f", 7));
      palm(c, t, 40, 1270, 1.5, 2); palm(c, t, 1055, 1280, 1.4, 6);
      figure2d(c, t, {.who = "diaz_canel_2027", .x = 315, .y = 1620, .s = 1.4, .face = t < 1.47 ? "deadpan" : "content", .pose = t < 1.47 ? "relaxed" : "point", .gaze = {0.65, t < 1.47 ? 0.0 : -0.25}, .blinks = blinkAt({0.6, 1.44, 3.0}), .shadow = false});
      c.beginPath(); c.roundRect(720, 900, 240, 330, 40); paint(c, bothInk("#8a4b3a", "#10131f", 8)); c.beginPath(); c.roundRect(752, 934, 176, 250, 26); paint(c, bothInk("#a8604a", "#10131f", 5));
      c.beginPath(); c.roundRect(120, 1180, 840, 56, 14); paint(c, bothInk("#7a5236", "#10131f", 7));
      for (double x : {200.0, 850.0}) { c.beginPath(); c.rect(x, 1236, 34, 330); paint(c, bothInk("#5d3e2a", "#10131f", 6)); }
      c.beginPath(); c.rect(724, 1140, 130, 40); paint(c, bothInk("#f7f3e6", "#10131f", 5));
      const double f = ease(t, 0.5, 2.4);
      dove(c, t, lerp(1200, 720, f), lerp(520, 690, f) + 18 * std::sin(t * 4), 1.15);
    });
    head(c, t, 0.89, "\u201CRESPECTFUL, SERIOUS AND", 300, 60, CREAM, DARK);
    head(c, t, 1.47, "RESPONSIBLE DIALOGUE\u201D", 394, 60, CREAM, DARK);
    head(c, t, 2.26, "STILL POSSIBLE, SAYS HAVANA", 1620, 52);
    motes(c, t, 14, "#fff3d0", 18, 3);
    reconstructionTag(c); sourceTag(c, "D\u00CDAZ-CANEL, VIA ANI, JAN. 1, 2027");
  });
}

// ------------------------------------------------------------------ 20-21 ending
std::shared_ptr<World> edgeShot() {
  return flatShot([](Canvas& c, double t) {
    cam(c, move2d(t, {540, 820, 1.2}, {540, 960, 1.0}, 0, 2.5), [&] {
      backdrop(c, "#141a3c", "#8a4f6a");
      for (int i = 0; i < 7; i++) cloud2d(c, std::fmod(rnd(i) * 1300 + t * 30, 1300) - 110, 240 + rnd(i + 3) * 520, 1.2 + rnd(i + 5), "rgba(38,30,66,.7)");
      seaBand(c, t, 1560, 2100, "#315a7c", "#0b1c3a");
      curve(c, {{-160, 990, 1}, {410, 990, 1}, {384, 1120}, {418, 1250}, {330, 1420}, {376, 1580}, {300, 1900, 1}, {-160, 1900, 1}}); paint(c, bothInk("#6a4a4e", "#10131f", 8));
      curve(c, {{1240, 990, 1}, {670, 990, 1}, {700, 1130}, {660, 1260}, {748, 1430}, {700, 1600}, {780, 1900, 1}, {1240, 1900, 1}}); paint(c, bothInk("#6a4a4e", "#10131f", 8));
      line(c, {{-160, 990}, {410, 990}}, "#c9a064", 22, false); line(c, {{670, 990}, {1240, 990}}, "#c9a064", 22, false);
      for (int i = 0; i < 10; i++) { const double k = std::fmod(t * 0.7 + rnd(i), 1.0); const double x = (i % 2 ? 690 : 392) + 40 * (rnd(i + 2) - 0.5); ell(c, x, 1000 + 700 * k * k, 9 + 8 * rnd(i + 4), 8 + 6 * rnd(i + 4), 0, bothInk("#8a6a64", "#10131f", 4)); }
      const bool look = t >= 1.84;
      const double wob = look ? 5 * std::sin((t - 1.84) * 11) : 0;
      figure2d(c, t, {.who = "trump_2026", .x = 300, .y = 990, .s = 0.92, .face = look ? "nervous" : "stern", .pose = look ? "brace" : "hipsHands", .gaze = {look ? 0.4 : 0.8, look ? 0.85 : 0.0}, .tilt = wob, .blinks = blinkAt({1.8})});
      figure2d(c, t, {.who = "diaz_canel_2027", .x = 780, .y = 990, .s = 0.92, .face = look ? "nervous" : "stern", .pose = look ? "brace" : "hipsHands", .gaze = {look ? -0.4 : -0.8, look ? 0.85 : 0.0}, .tilt = -wob, .blinks = blinkAt({1.76})});
    });
    if (t > 2.4 && t < 2.62) { c.fillStyle(Rgba(0.85f, 0.88f, 1, (float)(0.5 * (1 - (t - 2.4) / 0.22)))); c.fillRect(0, 0, 1080, 1920); }
    head(c, t, 1.84, "ONE STEP FROM THE EDGE", 300, 72, RED);
    motes(c, t, 30, "#e0c8ff", 60, 3);
    plate(c, "SYMBOLIC PICTURE", 540, 130, 38, DARK, WHITE);
  });
}

std::shared_ptr<World> bordersShot() {
  return flatShot([](Canvas& c, double t) {
    const MapProj m{-80.0, 22.2, 105, 540, 920};
    const vec2 hv = m.at(HAVANA_LON, HAVANA_LAT);
    cam(c, move2d(t, {hv.x, hv.y, 1.55}, {540, 960, 1.0}, 0, 2.2), [&] {
      caribbeanMap(c, t, m, mixHex("#e9b24f", "#e8503f", 0.45 + 0.35 * std::sin(t * 5)));
      rings(c, hv, t, 0.2, "#ff8a5c", 780, 4);
      const struct { double lon, lat, at; } pins[] = {{-81.6, 27.6, 0.9}, {-87.9, 20.6, 1.17}, {-77.2, 18.1, 1.44}, {-71.0, 19.0, 1.69}, {-77.9, 24.6, 0.75}};
      for (const auto& p : pins) mapPin(c, m, p.lon, p.lat, pop(t, p.at) * 0.9, "#ffd257");
      mapPin(c, m, HAVANA_LON, HAVANA_LAT, 1.1);
    });
    head(c, t, 0.22, "CONSEQUENCES CROSS BORDERS", 270, 60);
    const double k = pop(t, 1.95);
    if (k > 0.01) { words(c, "WHAT HAPPENS", 540, 430, 118 * k, WHITE, 20); words(c, "NEXT?", 540, 560, 150 * k, GOLD, 22); }
    head(c, t, 2.4, "FACTS AS OF JAN. 1, 2027", 1620, 46, CREAM, DARK);
    motes(c, t, 24, "#d9f3ff", 24, 3);
  });
}
}  // namespace

RK_SCENE(trump_cuba_crisis) {
  Film f = joinShots({
      {"hook_map", 3.47, hookMapShot}, {"hook_faceoff", 2.13, hookFaceoffShot}, {"jets", 2.53, jetsShot}, {"strike", 2.03, strikeShot},
      {"podium", 3.43, podiumShot}, {"claim", 1.73, claimShot}, {"denial", 2.0, denialShot}, {"crime", 4.37, crimeShot},
      {"embargo", 3.87, embargoShot}, {"oil", 2.47, oilShot}, {"people", 1.97, peopleShot}, {"blackout", 2.53, blackoutShot},
      {"pharmacy", 3.07, pharmacyShot}, {"blame", 4.23, blameShot}, {"severed", 4.23, severedShot}, {"capitol", 3.63, capitolShot},
      {"cia", 5.8, ciaShot}, {"notdone", 1.93, notdoneShot}, {"dialogue", 3.63, dialogueShot}, {"edge", 2.67, edgeShot}, {"borders", 3.93, bordersShot},
  });
  f.captions = {
#include "captions.inc"
  };
  return f;
}
