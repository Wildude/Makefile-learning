#pragma once
#include <paramFunc.hpp>
vflt ellipsoid(float u, float v);
struct Ellipsoid : public Surface {
    float a, b, c;
    Ellipsoid(float x = 1, float y = 1, float z = 1);
    vflt apply(float u, float v) const override;
};