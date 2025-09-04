#pragma once
#include <ellipsoidGeometry.hpp>
class GeoSphere : public GeoEllipsoid{
    public:
    GeoSphere(float radius = 1, int radiusSegments = 32, int heightSegments = 16);
};