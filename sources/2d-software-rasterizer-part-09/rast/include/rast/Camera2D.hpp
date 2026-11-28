#pragma once

#include "Mat3.hpp"
#include "Vec2.hpp"

namespace rast
{

// A camera that looks at a part of a 2D world: the world point `position` is in the center of the
// viewport (the surface we draw into), turned by `rotation` and enlarged by `zoom`.
struct Camera2D
{
    Vec2 position;         // The point of the world in the center of the viewport.
    float rotation = 0.0f; // In radians. When the camera turns clockwise, the world turns counter-clockwise.
    float zoom = 1.0f;     // Pixels per world unit: 2 shows everything twice as large.
    Vec2 viewportSize;     // The size of the viewport, in pixels.

    // The view matrix transforms world coordinates to the pixel coordinates of the viewport.
    // It undoes what the camera does: move the camera's position to the origin, turn the world
    // the other way, zoom, and move the origin to the center of the viewport.
    Mat3 ViewMatrix() const
    {
        return Mat3::Translation(0.5f * viewportSize) * Mat3::Scale({ zoom, zoom }) * Mat3::Rotation(-rotation) *
               Mat3::Translation(-position);
    }

    // Where a point of the world is in the viewport, in pixels.
    Vec2 WorldToScreen(Vec2 world) const { return ViewMatrix().TransformPoint(world); }

    // Which point of the world is at a position in the viewport, like the mouse.
    Vec2 ScreenToWorld(Vec2 screen) const { return ViewMatrix().Inverse().TransformPoint(screen); }
};

} // namespace rast
