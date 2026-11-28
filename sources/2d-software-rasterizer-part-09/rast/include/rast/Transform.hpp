#pragma once

#include "Mat3.hpp"
#include "Vec2.hpp"

namespace rast
{

// Where an object is, how it's turned, and how large it is, in the space of its parent
// (the world, or another object). ToMatrix turns these numbers into the matrix that
// transforms the object's own (local) coordinates to its parent's coordinates.
struct Transform2D
{
    Vec2 position;               // Where the pivot ends up, in the parent's coordinates.
    float rotation = 0.0f;       // In radians, clockwise on the screen.
    Vec2 scale = { 1.0f, 1.0f }; // A negative scale mirrors the object.
    Vec2 pivot;                  // The point of the object, in its own coordinates, that it turns and scales around.

    // First move the pivot to the origin, then scale, then rotate, then move the pivot to the position:
    // T(position) * R(rotation) * S(scale) * T(-pivot).
    Mat3 ToMatrix() const
    {
        return Mat3::Translation(position) * Mat3::Rotation(rotation) * Mat3::Scale(scale) * Mat3::Translation(-pivot);
    }
};

} // namespace rast
