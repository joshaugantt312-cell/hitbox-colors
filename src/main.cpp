// Hitbox Colors - recolors the player hitbox drawn by Mega Hack / GD in Geometry Dash 2.209x.

#include "helpers.hpp"
#include <Geode/modify/CCDrawNode.hpp>

class $modify(HCDrawNode, CCDrawNode) {
  bool drawPolygon(CCPoint* verts, unsigned int count, ccColor4F const& fill,
          float borderWidth, ccColor4F const& border, BorderAlignment alignment) {
    if (count == 4 && verts) {
      float minX = verts[0].x, maxX = verts[0].x, minY = verts[0].y, maxY = verts[0].y;
      for (unsigned int i = 1; i < count; i++) {
        minX = std::min(minX, verts[i].x); maxX = std::max(maxX, verts[i].x);
        minY = std::min(minY, verts[i].y); maxY = std::max(maxY, verts[i].y);
      }
      Box box = classify(minX, minY, maxX, maxY, fill, border);
      if (box != Box::None) {
        ccColor4F f, b;
        pickColors(box, fill, border, f, b);
        return CCDrawNode::drawPolygon(verts, count, f, borderWidth, b, alignment);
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
};
