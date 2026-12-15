#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/CCDrawNode.hpp>

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
  struct Colors {
    bool enabled = true;
    bool player2 = true;
    bool trail = true;
    ccColor4F outerFill, outerBorder, innerFill, innerBorder;
  } g_colors;

  unsigned int g_lastFrame = 0xFFFFFFFF;

  ccColor4F toF(ccColor4B const& c) {
    return { c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f };
  }

  ccColor4F hueColor(float hue, float alpha) {
    float h = hue * 6.f;
    float x = 1.f - std::fabs(std::fmod(h, 2.f) - 1.f);
    float r = 0, g = 0, b = 0;
    switch (static_cast<int>(h) % 6) {
      case 0: r = 1; g = x; break;
      case 1: r = x; g = 1; break;
      case 2: g = 1; b = x; break;
      case 3: g = x; b = 1; break;
      case 4: r = x; b = 1; break;
      default: r = 1; b = x; break;
    }
    return { r, g, b, alpha };
  }

  // Read settings once per frame.
  void refreshColors() {
    unsigned int frame = CCDirector::get()->getTotalFrames();
    if (frame == g_lastFrame) return;
    g_lastFrame = frame;

    auto mod = Mod::get();
    g_colors.enabled = mod->getSettingValue<bool>("enabled");
    g_colors.player2 = mod->getSettingValue<bool>("recolor-player-2");
    g_colors.trail   = mod->getSettingValue<bool>("recolor-trail");
    g_colors.outerFill   = toF(mod->getSettingValue<ccColor4B>("outer-fill"));
    g_colors.outerBorder = toF(mod->getSettingValue<ccColor4B>("outer-border"));
    g_colors.innerFill   = toF(mod->getSettingValue<ccColor4B>("inner-fill"));
    g_colors.innerBorder = toF(mod->getSettingValue<ccColor4B>("inner-border"));

    if (mod->getSettingValue<bool>("rainbow")) {
      float speed = static_cast<float>(mod->getSettingValue<double>("rainbow-speed"));
      float t = static_cast<float>(frame) / 60.f;
      float hue = std::fmod(t * speed, 1.f);
      float hue2 = std::fmod(hue + 0.5f, 1.f);
      g_colors.outerBorder = hueColor(hue, g_colors.outerBorder.a);
      g_colors.outerFill   = hueColor(hue, g_colors.outerFill.a);
      g_colors.innerBorder = hueColor(hue2, g_colors.innerBorder.a);
      g_colors.innerFill   = hueColor(hue2, g_colors.innerFill.a);
    }
  }

  GJBaseGameLayer* currentLayer() {
    if (auto pl = PlayLayer::get()) return pl;
    if (auto el = LevelEditorLayer::get()) return el;
    return nullptr;
  }

  enum class Box { None, Outer, Inner };

  bool reddish(ccColor4F const& c) { return c.r > 0.5f && c.r > c.b + 0.2f && c.r > c.g + 0.2f; }
  bool bluish(ccColor4F const& c)  { return c.b > 0.5f && c.b > c.r + 0.2f; }

  Box classifyFor(PlayerObject* player, float minX, float minY, float maxX, float maxY,
          ccColor4F const& fill, ccColor4F const& border) {
    if (!player) return Box::None;

    CCRect outer = player->getObjectRect();
    float ow = outer.size.width, oh = outer.size.height;
    float w = maxX - minX, h = maxY - minY;
    if (ow <= 0.f || oh <= 0.f || w <= 0.f || h <= 0.f) return Box::None;

    if (!g_colors.trail) {
      // only the box at the player's current position
      float cx = (minX + maxX) / 2.f, cy = (minY + maxY) / 2.f;
      if (std::fabs(cx - outer.getMidX()) > 2.f || std::fabs(cy - outer.getMidY()) > 2.f)
        return Box::None;
    }

    bool isRed = reddish(border) || (border.a == 0.f && reddish(fill));
    bool isBlue = bluish(border) || (border.a == 0.f && bluish(fill));

    // outer: same size as the player's hitbox, drawn red
    if (isRed && std::fabs(w - ow) < 1.5f && std::fabs(h - oh) < 1.5f)
      return Box::Outer;

    // inner: 15-55% of the player's size, same shape, drawn blue
    float rw = w / ow, rh = h / oh;
    if (isBlue && rw > 0.15f && rw < 0.55f && rh > 0.15f && rh < 0.55f &&
      std::fabs(rw - rh) < 0.12f)
      return Box::Inner;

    return Box::None;
  }

  Box classify(float minX, float minY, float maxX, float maxY,
        ccColor4F const& fill, ccColor4F const& border) {
    auto layer = currentLayer();
    if (!layer) return Box::None;
    refreshColors();
    if (!g_colors.enabled) return Box::None;

    Box b = classifyFor(layer->m_player1, minX, minY, maxX, maxY, fill, border);
    if (b == Box::None && g_colors.player2)
      b = classifyFor(layer->m_player2, minX, minY, maxX, maxY, fill, border);
    return b;
  }

  // Pick the colors to actually draw with.
  void pickColors(Box box, ccColor4F const& fill, ccColor4F const& border,
          ccColor4F& outFill, ccColor4F& outBorder) {
    switch (box) {
      case Box::Outer:
        outFill = fill.a == 0.f ? fill : g_colors.outerFill;
        outBorder = g_colors.outerBorder;
        break;
      case Box::Inner:
        outFill = fill.a == 0.f ? fill : g_colors.innerFill;
        outBorder = g_colors.innerBorder;
        break;
      default:
        outFill = fill;
        outBorder = border;
    }
  }
}

