#pragma once
#include <surfaceGeometry.hpp>
class GeoEllipsoid : public GeoSurface{
    public:
    GeoEllipsoid(float width = 1, float height = 1, float depth = 1, int radiusSegments = 32, int heightSegments = 16);
};