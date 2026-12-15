// Hitbox Colors - recolors the player hitbox drawn by Mega Hack / GD in Geometry Dash 2.209x.

#include "trail.hpp"
#include <Geode/modify/CCDrawNode.hpp>

class $modify(HCDrawNode, CCDrawNode) {
  bool drawPolygon(CCPoint* verts, unsigned int count, ccColor4F const& fill,
          float borderWidth, ccColor4F const& border, BorderAlignment alignment) {
    if (verts && count >= 3) {
      ccColor4F f, b;
      if (count == 4) {
        // side lengths, so rotated boxes match too
        float a = dist(verts[0], verts[1]), c = dist(verts[1], verts[2]);
        float cx = (verts[0].x + verts[1].x + verts[2].x + verts[3].x) / 4.f;
        float cy = (verts[0].y + verts[1].y + verts[2].y + verts[3].y) / 4.f;
        bool aIsWidth = std::fabs(verts[0].y - verts[1].y) <= std::fabs(verts[0].x - verts[1].x);
        float w = aIsWidth ? a : c, h = aIsWidth ? c : a;
        Box box = classify(cx - w / 2.f, cy - h / 2.f, cx + w / 2.f, cy + h / 2.f, fill, border);
        if (box != Box::None) {
          pickColors(box, fill, border, f, b);
          return CCDrawNode::drawPolygon(verts, count, f, borderWidth, b, alignment);
        }
      }
      float minX = verts[0].x, maxX = verts[0].x, minY = verts[0].y, maxY = verts[0].y;
      for (unsigned int i = 1; i < count; i++) {
        minX = std::min(minX, verts[i].x); maxX = std::max(maxX, verts[i].x);
        minY = std::min(minY, verts[i].y); maxY = std::max(maxY, verts[i].y);
      }
      if (isRedPlayerShape(minX, minY, maxX, maxY, fill, border)) {
        outerColors(fill, f, b);
        return CCDrawNode::drawPolygon(verts, count, f, borderWidth, b, alignment);
      }
    }
    return CCDrawNode::drawPolygon(verts, count, fill, borderWidth, border, alignment);
  }

  bool drawRect(CCRect const& rect, ccColor4F const& fill, float borderWidth,
         ccColor4F const& border, BorderAlignment alignment) {
    ccColor4F f, b;
    Box box = classify(rect.getMinX(), rect.getMinY(), rect.getMaxX(), rect.getMaxY(), fill, border);
    if (box != Box::None) {
      pickColors(box, fill, border, f, b);
      return CCDrawNode::drawRect(rect, f, borderWidth, b, alignment);
    }
    if (isRedPlayerShape(rect.getMinX(), rect.getMinY(), rect.getMaxX(), rect.getMaxY(), fill, border)) {
      outerColors(fill, f, b);
      return CCDrawNode::drawRect(rect, f, borderWidth, b, alignment);
    }
    return CCDrawNode::drawRect(rect, fill, borderWidth, border, alignment);
  }

  bool drawRect(CCPoint const& p1, CCPoint const& p2, ccColor4F const& fill, float borderWidth,
         ccColor4F const& border, BorderAlignment alignment) {
    ccColor4F f, b;
    float x0 = std::min(p1.x, p2.x), y0 = std::min(p1.y, p2.y), x1 = std::max(p1.x, p2.x), y1 = std::max(p1.y, p2.y);
    Box box = classify(x0, y0, x1, y1, fill, border);
    if (box != Box::None) {
      pickColors(box, fill, border, f, b);
      return CCDrawNode::drawRect(p1, p2, f, borderWidth, b, alignment);
    }
    if (isRedPlayerShape(x0, y0, x1, y1, fill, border)) {
      outerColors(fill, f, b);
      return CCDrawNode::drawRect(p1, p2, f, borderWidth, b, alignment);
    }
    return CCDrawNode::drawRect(p1, p2, fill, borderWidth, border, alignment);
  }

  bool drawCircle(CCPoint const& c, float r, ccColor4F const& fill, float borderWidth,
          ccColor4F const& border, unsigned int segments) {
    if (isRedPlayerShape(c.x - r, c.y - r, c.x + r, c.y + r, fill, border)) {
      ccColor4F f, b;
      outerColors(fill, f, b);
      return CCDrawNode::drawCircle(c, r, f, borderWidth, b, segments);
    }
    return CCDrawNode::drawCircle(c, r, fill, borderWidth, border, segments);
  }
};
