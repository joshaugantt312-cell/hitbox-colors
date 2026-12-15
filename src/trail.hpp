#pragma once
#include "helpers.hpp"
#include <unordered_set>

namespace {
  // Grid of cells the player has passed through this attempt (for trail shapes).
  std::unordered_set<long long> g_cells;
  float g_lastX = -1e9f;
  unsigned int g_trackFrame = 0xFFFFFFFF;

  long long cellKey(int a, int b) { return (static_cast<long long>(a) << 32) ^ static_cast<unsigned int>(b); }

  void track(GJBaseGameLayer* l) {
    unsigned int f = CCDirector::get()->getTotalFrames();
    if (f == g_trackFrame) return;
    g_trackFrame = f;
    PlayerObject* ps[2] = { l->m_player1, l->m_player2 };
    for (int i = 0; i < 2; i++) {
      if (!ps[i]) continue;
      CCRect r = ps[i]->getObjectRect();
      float x = r.getMidX(), y = r.getMidY();
      if (i == 0) {
        if (x < g_lastX - 30.f) g_cells.clear(); // new attempt / respawn
        g_lastX = x;
      }
      g_cells.insert(cellKey(static_cast<int>(std::floor(x / 6.f)), static_cast<int>(std::floor(y / 6.f))));
    }
    if (g_cells.size() > 300000) g_cells.clear();
  }

  bool onPath(float x, float y) {
    int cx = static_cast<int>(std::floor(x / 6.f)), cy = static_cast<int>(std::floor(y / 6.f));
    for (int dx = -1; dx <= 1; dx++)
      for (int dy = -1; dy <= 1; dy++)
        if (g_cells.count(cellKey(cx + dx, cy + dy))) return true;
    return false;
  }

  // Any red, roughly player-sized square or circle sitting on the player's path.
  bool isRedPlayerShape(float minX, float minY, float maxX, float maxY,
                        ccColor4F const& fill, ccColor4F const& border) {
    auto l = currentLayer();
    if (!l || !l->m_player1) return false;
    refreshColors();
    if (!g_colors.enabled) return false;
    if (!(reddish(border) || (border.a == 0.f && reddish(fill)))) return false;
    track(l);

    float w = maxX - minX, h = maxY - minY;
    float size = std::max(w, h);
    if (size <= 0.f || std::min(w, h) / size < 0.5f) return false;

    CCRect o = l->m_player1->getObjectRect();
    float s = std::max(o.size.width, o.size.height);
    if (s <= 0.f || size < s * 0.5f || size > s * 1.6f) return false;

    float cx = (minX + maxX) / 2.f, cy = (minY + maxY) / 2.f;
    if (g_colors.trail) return onPath(cx, cy);
    return std::fabs(cx - o.getMidX()) < 3.f && std::fabs(cy - o.getMidY()) < 3.f;
  }

  float dist(CCPoint const& a, CCPoint const& b) { return std::hypot(a.x - b.x, a.y - b.y); }

  void outerColors(ccColor4F const& fill, ccColor4F& f, ccColor4F& b) {
    f = fill.a == 0.f ? fill : g_colors.outerFill;
    b = g_colors.outerBorder;
  }
}

