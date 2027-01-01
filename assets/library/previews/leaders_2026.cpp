// Reference sheet of the two leaders: views, faces and poses. short.py stills assets/library/previews/leaders_2026.cpp 0,1 --full
#include "../characters/trump_2026.h"
#include "../characters/xi_jinping_2026.h"
using namespace rk;
namespace {
N sheet(const std::string& who) {
  struct Cell { const char *label, *face, *pose; double yaw; }; const Cell cells[] = {{"neutral", "deadpan", "stand", 0}, {"three-quarter", "deadpan", "relaxed", 0.75}, {"side", "deadpan", "relaxed", 1.2}, {"speaking", "talk", "point", 0.3}, {"stern", "stern", "handOnHip", -0.25}, {"surprised", "surprised", "shrug", 0.1}, {"angry", "angry", "point", 0.4}, {"content", "content", "wave", 0.2}, {"think", "suspicious", "think", -0.4}};
  auto t = tex(1080, 1920, [&](Canvas& c) { c.fillStyle("#e4ebf5"); c.fillRect(0, 0, 1080, 1920); FaceLight l; for (int i = 0; i < 9; i++) { const double x = 180 + (i % 3) * 360, y = 560 + (i / 3) * 640; Key k; k.face = cells[i].face; k.pose = cells[i].pose; k.yaw = cells[i].yaw; drawPerson(c, who, k, x, y, 0.8, false, l); c.fillStyle("#262a33"); c.fillRect(x - 176, y + 14, 352, 40); c.fillStyle("#ffffff"); c.textAlign("center"); c.font("ArchivoNarrow-Bold", 30); c.fillText(who + std::string("  ") + cells[i].label, x, y + 44); } });
  return plane(9, 16, surf("#ffffff", {.pattern = Pat::None, .map = t, .unlit = true, .fog = false}));
}
std::shared_ptr<World> card(const std::string& who) { auto w = std::make_shared<World>("office"); w->look.vig = 0; w->look.haze = 0; w->add(sheet(who)); w->camera = [](double, Camera& c) { c.pos = {0, 0, 10}; c.lookAt({0, 0, 0}); c.fov = 2 * std::atan(0.8) * 180 / PI; }; return w; }
}  // namespace
RK_SCENE(leaders_2026) { return joinShots({{"trump", 1, [] { return card("trump_2026"); }}, {"xi", 1, [] { return card("xi_jinping_2026"); }}}); }
