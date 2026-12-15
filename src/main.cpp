// Hitbox Colors - recolors the player's hitbox in Geometry Dash 2.209x.
//
// How it works:
//   Mega Hack's "Show Hitboxes" (and GD's own practice-mode hitboxes) draw
//   everything through GJBaseGameLayer::updateDebugDraw onto a CCDrawNode.
//   While that function runs, we watch every polygon it draws. Any 4-sided
//   polygon centered on a player is that player's hitbox, so we swap its
//   colors for the ones you picked in the mod settings. Nothing else
//   (spikes, blocks, orbs...) is touched.

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/CCDrawNode.hpp>

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace {
    // Set only while updateDebugDraw is running.
    GJBaseGameLayer* g_drawingLayer = nullptr;

    // Settings cached once per frame so we don't read them for every polygon.
    struct Colors {
        bool enabled = true;
        bool player2 = true;
        ccColor4F outerFill, outerBorder, innerFill, innerBorder;
    } g_colors;

    ccColor4F toF(ccColor4B const& c) {
        return { c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f };
    }

    // hue in [0,1) -> rgb with the given alpha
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

    void refreshColors() {
        auto mod = Mod::get();
        g_colors.enabled = mod->getSettingValue<bool>("enabled");
        g_colors.player2 = mod->getSettingValue<bool>("recolor-player-2");
        g_colors.outerFill   = toF(mod->getSettingValue<ccColor4B>("outer-fill"));
        g_colors.outerBorder = toF(mod->getSettingValue<ccColor4B>("outer-border"));
        g_colors.innerFill   = toF(mod->getSettingValue<ccColor4B>("inner-fill"));
        g_colors.innerBorder = toF(mod->getSettingValue<ccColor4B>("inner-border"));

        if (mod->getSettingValue<bool>("rainbow")) {
            float speed = static_cast<float>(mod->getSettingValue<double>("rainbow-speed"));
            float t = static_cast<float>(CCDirector::get()->getTotalFrames()) / 60.f;
            float hue = std::fmod(t * speed, 1.f);
            g_colors.outerBorder = hueColor(hue, g_colors.outerBorder.a);
            g_colors.outerFill   = hueColor(hue, g_colors.outerFill.a);
            // inner box is offset by half a cycle so the two stay distinguishable
            float hue2 = std::fmod(hue + 0.5f, 1.f);
            g_colors.innerBorder = hueColor(hue2, g_colors.innerBorder.a);
            g_colors.innerFill   = hueColor(hue2, g_colors.innerFill.a);
        }
    }

    enum class Box { None, Outer, Inner };

    // Decide whether a polygon is a player's outer box, inner box, or neither.
    Box classify(CCPoint const* verts, unsigned int count, PlayerObject* player) {
        if (!player || count != 4) return Box::None;

        float minX = verts[0].x, maxX = verts[0].x;
        float minY = verts[0].y, maxY = verts[0].y;
        for (unsigned int i = 1; i < count; i++) {
            minX = std::min(minX, verts[i].x); maxX = std::max(maxX, verts[i].x);
            minY = std::min(minY, verts[i].y); maxY = std::max(maxY, verts[i].y);
        }

        CCRect outer = player->getObjectRect();
        CCPoint center = { outer.getMidX(), outer.getMidY() };
        CCPoint polyCenter = { (minX + maxX) / 2.f, (minY + maxY) / 2.f };

        // must be centered on the player
        if (std::fabs(polyCenter.x - center.x) > 1.5f || std::fabs(polyCenter.y - center.y) > 1.5f)
            return Box::None;

        float outerSize = std::max(outer.size.width, outer.size.height);
        float polySize = std::max(maxX - minX, maxY - minY);
        if (outerSize <= 0.f || polySize <= 0.f) return Box::None;

        // rotated outer box can be up to ~1.42x wider than the axis-aligned one
        if (polySize > outerSize * 1.5f) return Box::None;

        return polySize < outerSize * 0.6f ? Box::Inner : Box::Outer;
    }
}

class $modify(HCGameLayer, GJBaseGameLayer) {
    void updateDebugDraw() {
        refreshColors();
        g_drawingLayer = this;
        GJBaseGameLayer::updateDebugDraw();
        g_drawingLayer = nullptr;
    }
};

class $modify(HCDrawNode, CCDrawNode) {
    bool drawPolygon(CCPoint* verts, unsigned int count, ccColor4F const& fill,
                     float borderWidth, ccColor4F const& border) {
        if (!g_drawingLayer || !g_colors.enabled) {
            return CCDrawNode::drawPolygon(verts, count, fill, borderWidth, border);
        }

        Box box = classify(verts, count, g_drawingLayer->m_player1);
        if (box == Box::None && g_colors.player2) {
            box = classify(verts, count, g_drawingLayer->m_player2);
        }

        switch (box) {
            case Box::Outer:
                return CCDrawNode::drawPolygon(verts, count, g_colors.outerFill, borderWidth, g_colors.outerBorder);
            case Box::Inner:
                return CCDrawNode::drawPolygon(verts, count, g_colors.innerFill, borderWidth, g_colors.innerBorder);
            default:
                return CCDrawNode::drawPolygon(verts, count, fill, borderWidth, border);
        }
    }
};
