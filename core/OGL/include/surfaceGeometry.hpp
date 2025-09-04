#pragma once
#include <ellipsoidSurface.hpp>
#include <Geometry.hpp>
class GeoSurface : public Geometry{
    public:
    GeoSurface(const Surface& surface, float uStart, float uEnd, int uResolution,
    float vStart, float vEnd, int vResolution);
};