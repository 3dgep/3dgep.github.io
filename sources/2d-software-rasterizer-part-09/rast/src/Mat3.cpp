#include <rast/Mat3.hpp>

#include <cmath>

namespace rast
{

Mat3 Mat3::Rotation(float angle)
{
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    return { { c, -s, 0.0f, //
               s, c, 0.0f,  //
               0.0f, 0.0f, 1.0f } };
}

Mat3 Mat3::Inverse() const
{
    const Mat3& m = *this;

    // An affine matrix first does the 2 x 2 part (a b, c d), and then translates by (tx, ty).
    // The inverse undoes them in the opposite order: first the translation, then the 2 x 2 part.
    const float a = m[0, 0], b = m[0, 1], tx = m[0, 2];
    const float c = m[1, 0], d = m[1, 1], ty = m[1, 2];

    // The inverse of a 2 x 2 matrix: swap a and d, negate b and c, and divide by the determinant.
    const float inverseDeterminant = 1.0f / (a * d - b * c);
    const float ia = d * inverseDeterminant, ib = -b * inverseDeterminant;
    const float ic = -c * inverseDeterminant, id = a * inverseDeterminant;

    // Undoing the translation first means translating by -t, and then the inverse 2 x 2 part
    // turns that translation too: the new translation is -(inverse 2 x 2 part) * t.
    return { { ia, ib, -(ia * tx + ib * ty), //
               ic, id, -(ic * tx + id * ty), //
               0.0f, 0.0f, 1.0f } };
}

} // namespace rast
