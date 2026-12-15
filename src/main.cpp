// Hitbox Colors - recolors the player hitbox drawn by Mega Hack / GD in Geometry Dash 2.209x.

#include "helpers.hpp"
#include <Geode/modify/CCDrawNode.hpp>

namespace {
  float dist(CCPoint const& a, CCPoint const& b) { return std::hypot(a.x - b.x, a.y - b.y); }

  // Circle drawn around the player (red by default) -> outer colors.
  bool isPlayerCircle(CCPoint const& c, float r, ccColor4F const& fill, ccColor4F const& border) {
    auto layer = currentLayer();
    if (!layer) return false;
    refreshColors();
    if (!g_colors.enabled) return false;
    if (!(reddish(border) || (border.a == 0.f && reddish(fill)))) return false;
    PlayerObject* ps[2] = { layer->m_player1, g_colors.player2 ? layer->m_player2 : nullptr };
    for (auto p : ps) {
      if (!p) continue;
      CCRect o = p->getObjectRect();
      float s = std::max(o.size.width, o.size.height);
      if (s <= 0.f || r < s * 0.3f || r > s * 0.8f) continue;
      if (!g_colors.trail && dist(c, { o.getMidX(), o.getMidY() }) > 2.f) continue;
      return true;
    }
    return false;
  }
}

class $modify(HCDrawNode, CCDrawNode) {
  bool drawPolygon(CCPoint* verts, unsigned int count, ccColor4F const& fill,
          float borderWidth, ccColor4F const& border, BorderAlignment alignment) {
    if (count == 4 && verts) {
      // use side lengths so rotated boxes match too
      float a = dist(verts[0], verts[1]), b = dist(verts[1], verts[2]);
      float cx = (verts[0].x + verts[1].x + verts[2].x + verts[3].x) / 4.f;
      float cy = (verts[0].y + verts[1].y + verts[2].y + verts[3].y) / 4.f;
      bool aIsWidth = std::fabs(verts[0].y - verts[1].y) <= std::fabs(verts[0].x - verts[1].x);
      float w = aIsWidth ? a : b, h = aIsWidth ? b : a;
      Box box = classify(cx - w / 2.f, cy - h / 2.f, cx + w / 2.f, cy + h / 2.f, fill, border);
      if (box != Box::None) {
        ccColor4F f, bc;
        pickColors(box, fill, border, f, bc);
        return CCDrawNode::drawPolygon(verts, count, f, borderWidth, bc, alignment);
      }
    }
    return CCDrawNode::drawPolygon(verts, count, fill, borderWidth, border, alignment);
  }

  bool drawRect(CCRect const& rect, ccColor4F const& fill, float borderWidth,
         ccColor4F const& border, BorderAlignment alignment) {
    Box box = classify(rect.getMinX(), rect.getMinY(), rect.getMaxX(), rect.getMaxY(), fill, border);
    if (box != Box::None) {
      ccColor4F f, b;
      pickColors(box, fill, border, f, b);
      return CCDrawNode::drawRect(rect, f, borderWidth, b, alignment);
    }
    return CCDrawNode::drawRect(rect, fill, borderWidth, border, alignment);
  }

  bool drawRect(CCPoint const& p1, CCPoint const& p2, ccColor4F const& fill, float borderWidth,
         ccColor4F const& border, BorderAlignment alignment) {
    Box box = classify(std::min(p1.x, p2.x), std::min(p1.y, p2.y),
             std::max(p1.x, p2.x), std::max(p1.y, p2.y), fill, border);
    if (box != Box::None) {
      ccColor4F f, b;
      pickColors(box, fill, border, f, b);
      return CCDrawNode::drawRect(p1, p2, f, borderWidth, b, alignment);
    }
    return CCDrawNode::drawRect(p1, p2, fill, borderWidth, border, alignment);
  }

  bool drawCircle(CCPoint const& c, float r, ccColor4F const& fill, float borderWidth,
          ccColor4F const& border, unsigned int segments) {
    if (isPlayerCircle(c, r, fill, border)) {
      ccColor4F f = fill.a == 0.f ? fill : g_colors.outerFill;
      return CCDrawNode::drawCircle(c, r, f, borderWidth, g_colors.outerBorder, segments);
    }
    return CCDrawNode::drawCircle(c, r, fill, borderWidth, border, segments);
  }
};
