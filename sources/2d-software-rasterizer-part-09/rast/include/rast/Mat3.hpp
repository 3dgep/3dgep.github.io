#pragma once

#include "Vec2.hpp"

#include <array>
#include <cstddef>

namespace rast
{

// A 3 x 3 matrix that transforms 2D points and directions, in homogeneous coordinates:
// a point (x, y) is the column vector (x, y, 1), and a direction is (x, y, 0).
// The matrix multiplies column vectors from the left: p' = M * p. So in the product A * B,
// B transforms first, and A transforms the result.
//
// m[row, column], like in the math: the first two columns are where the x-axis and the y-axis go,
// and the last column is the translation. The last row of an affine transform is (0, 0, 1).
struct Mat3
{
    std::array<float, 9> elements{ 1.0f, 0.0f, 0.0f, //
                                   0.0f, 1.0f, 0.0f, //
                                   0.0f, 0.0f, 1.0f };

    constexpr float& operator[](std::size_t row, std::size_t column) { return elements[row * 3 + column]; }
    constexpr float operator[](std::size_t row, std::size_t column) const { return elements[row * 3 + column]; }

    // The matrix that changes nothing (a default Mat3 is one too).
    static constexpr Mat3 Identity() { return {}; }

    // Moves every point by the offset.
    static constexpr Mat3 Translation(Vec2 offset)
    {
        return { { 1.0f, 0.0f, offset.x, //
                   0.0f, 1.0f, offset.y, //
                   0.0f, 0.0f, 1.0f } };
    }

    // Turns around the origin by an angle in radians. The y-axis points down on the screen,
    // so a positive angle turns clockwise, as we see it.
    static Mat3 Rotation(float angle);

    // Scales along the x-axis and the y-axis. A negative scale mirrors.
    static constexpr Mat3 Scale(Vec2 scale)
    {
        return { { scale.x, 0.0f, 0.0f, //
                   0.0f, scale.y, 0.0f, //
                   0.0f, 0.0f, 1.0f } };
    }

    // The matrix that does b first, and then a.
    friend constexpr Mat3 operator*(const Mat3& a, const Mat3& b)
    {
        Mat3 result;
        for (std::size_t row = 0; row < 3; ++row)
        {
            for (std::size_t column = 0; column < 3; ++column)
            {
                result[row, column] = a[row, 0] * b[0, column] + a[row, 1] * b[1, column] + a[row, 2] * b[2, column];
            }
        }
        return result;
    }

    // Transforms a point, (x, y, 1): it is rotated, scaled and translated.
    constexpr Vec2 TransformPoint(Vec2 p) const
    {
        const Mat3& m = *this;
        return { m[0, 0] * p.x + m[0, 1] * p.y + m[0, 2], m[1, 0] * p.x + m[1, 1] * p.y + m[1, 2] };
    }

    // Transforms a direction, (x, y, 0): it is rotated and scaled, but not translated.
    constexpr Vec2 TransformVector(Vec2 v) const
    {
        const Mat3& m = *this;
        return { m[0, 0] * v.x + m[0, 1] * v.y, m[1, 0] * v.x + m[1, 1] * v.y };
    }

    // How much the matrix scales areas. It's negative when the matrix mirrors,
    // and then a clockwise triangle becomes counter-clockwise.
    constexpr float Determinant() const
    {
        const Mat3& m = *this;
        return m[0, 0] * (m[1, 1] * m[2, 2] - m[1, 2] * m[2, 1]) - m[0, 1] * (m[1, 0] * m[2, 2] - m[1, 2] * m[2, 0]) +
               m[0, 2] * (m[1, 0] * m[2, 1] - m[1, 1] * m[2, 0]);
    }

    // The matrix that undoes this one. The matrix must be affine (its last row is 0, 0, 1),
    // and its determinant must not be 0: a matrix that squashes everything onto a line
    // (or a point) can't be undone.
    Mat3 Inverse() const;

    constexpr bool operator==(const Mat3&) const = default;
};

static_assert(Mat3::Translation({ 2.0f, 3.0f }).TransformPoint({ 1.0f, 1.0f }) == Vec2{ 3.0f, 4.0f });
static_assert(Mat3::Translation({ 2.0f, 3.0f }).TransformVector({ 1.0f, 1.0f }) == Vec2{ 1.0f, 1.0f });
static_assert((Mat3::Translation({ 2.0f, 0.0f }) * Mat3::Scale({ 3.0f, 3.0f })).TransformPoint({ 1.0f, 1.0f }) ==
              Vec2{ 5.0f, 3.0f });
static_assert(Mat3::Scale({ -1.0f, 1.0f }).Determinant() == -1.0f);

} // namespace rast
