// Hitbox Colors tab for Mega Hack (uses github.com/slgman/Mega-Hack-Extensions).

#include <Geode/Geode.hpp>
#include <Geode/ui/ColorPickPopup.hpp>
#include <mh/mh.hpp>

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
  mh::Tab g_tab("HITBOX_COLORS", "Hitbox Colors");
  bool g_syncing = false;

  ccColor4B getC(std::string const& k) { return Mod::get()->getSettingValue<ccColor4B>(k); }
  void setC(std::string const& k, ccColor4B c) { Mod::get()->setSettingValue<ccColor4B>(k, c); }

  GLubyte byte(double v) { return static_cast<GLubyte>(std::clamp(std::lround(v), 0L, 255L)); }

  void writeColor(std::string const& which, std::string const& up) {
    if (g_syncing) return;
    GLubyte r = byte(g_tab.get<double>(up + "_R"));
    GLubyte g = byte(g_tab.get<double>(up + "_G"));
    GLubyte b = byte(g_tab.get<double>(up + "_B"));
    GLubyte fa = byte(g_tab.get<double>(up + "_FILL") * 2.55);
    GLubyte ba = getC(which + "-border").a;
    setC(which + "-border", { r, g, b, ba == 0 ? GLubyte(255) : ba });
    setC(which + "-fill", { r, g, b, fa });
  }

  void syncFromSettings() {
    g_syncing = true;
    auto mod = Mod::get();
    g_tab.set("ENABLED", mod->getSettingValue<bool>("enabled"));
    g_tab.set("TRAIL", mod->getSettingValue<bool>("recolor-trail"));
    g_tab.set("PLAYER2", mod->getSettingValue<bool>("recolor-player-2"));
    g_tab.set("RAINBOW", mod->getSettingValue<bool>("rainbow"));
    g_tab.set("RAINBOW_SPEED", mod->getSettingValue<double>("rainbow-speed"));
    for (auto [which, up] : { std::pair{ "outer", "OUTER" }, std::pair{ "inner", "INNER" } }) {
      auto c = getC(std::string(which) + "-border");
      auto f = getC(std::string(which) + "-fill");
      g_tab.set(std::string(up) + "_R", static_cast<int64_t>(c.r));
      g_tab.set(std::string(up) + "_G", static_cast<int64_t>(c.g));
      g_tab.set(std::string(up) + "_B", static_cast<int64_t>(c.b));
      g_tab.set(std::string(up) + "_FILL", std::round(f.a / 2.55));
    }
    g_syncing = false;
  }

  void openWheel(std::string key) {
    queueInMainThread([key] {
      auto popup = ColorPickPopup::create(getC(key));
      popup->setCallback([key](ccColor4B const& c) {
        setC(key, c);
        syncFromSettings();
      });
      popup->show();
    });
  }

  void colorRow(mh::Tab& tab, std::string const& which, std::string const& up, std::string const& label) {
    auto c = getC(which + "-border");
    auto f = getC(which + "-fill");
    auto onChange = [which, up](double) { writeColor(which, up); };
    mh::Range rgb{ .min = 0, .max = 255, .step = 5 };
    tab.layout(up + "_ROW", label, [&](mh::Layout& row) {
      row.integer(up + "_R", "R", c.r, rgb, onChange)
         .integer(up + "_G", "G", c.g, rgb, onChange)
         .integer(up + "_B", "B", c.b, rgb, onChange);
    });
    tab.spinner(up + "_FILL", label + " Fill %", std::round(f.a / 2.55),
                { .min = 0, .max = 100, .step = 5 }, onChange);
  }

  void buildTab() {
    auto mod = Mod::get();
    g_tab.persist(false);

    g_tab.checkbox("ENABLED", "Enabled", mod->getSettingValue<bool>("enabled"),
                   [](bool v) { if (!g_syncing) Mod::get()->setSettingValue<bool>("enabled", v); })
         .checkbox("TRAIL", "Recolor Hitbox Trail", mod->getSettingValue<bool>("recolor-trail"),
                   [](bool v) { if (!g_syncing) Mod::get()->setSettingValue<bool>("recolor-trail", v); })
         .checkbox("PLAYER2", "Recolor Player 2", mod->getSettingValue<bool>("recolor-player-2"),
                   [](bool v) { if (!g_syncing) Mod::get()->setSettingValue<bool>("recolor-player-2", v); });

    g_tab.layout("WHEEL_OUTER_ROW", "Outer Color Wheel", [](mh::Layout& row) {
           row.button("WHEEL_OUTER", "Outline", [] { openWheel("outer-border"); })
              .button("WHEEL_OUTER_FILL", "Fill", [] { openWheel("outer-fill"); });
         })
         .layout("WHEEL_INNER_ROW", "Inner Color Wheel", [](mh::Layout& row) {
           row.button("WHEEL_INNER", "Outline", [] { openWheel("inner-border"); })
              .button("WHEEL_INNER_FILL", "Fill", [] { openWheel("inner-fill"); });
         });

    colorRow(g_tab, "outer", "OUTER", "Outer Hitbox");
    colorRow(g_tab, "inner", "INNER", "Inner Hitbox");

    g_tab.checkbox("RAINBOW", "Rainbow Mode", mod->getSettingValue<bool>("rainbow"),
                   [](bool v) { if (!g_syncing) Mod::get()->setSettingValue<bool>("rainbow", v); })
         .spinner("RAINBOW_SPEED", "Rainbow Speed", mod->getSettingValue<double>("rainbow-speed"),
                  { .min = 0.05, .max = 5.0, .step = 0.05 },
                  [](double v) { if (!g_syncing) Mod::get()->setSettingValue<double>("rainbow-speed", v); })
         .onOpen([] { syncFromSettings(); });

    if (!g_tab.registerTab()) {
      log::error("Hitbox Colors: couldn't add the Mega Hack tab: {}", g_tab.lastError());
      return;
    }
    syncFromSettings();
    log::info("Hitbox Colors: Mega Hack tab added");
  }
}

$on_mod(Loaded) {
  mh::onReady([] { buildTab(); });
}
