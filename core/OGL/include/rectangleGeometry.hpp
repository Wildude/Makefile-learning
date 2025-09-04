#pragma once
#include <Geometry.hpp>
class GeoRect : public Geometry{
    float width, height;
    public:
    GeoRect(float width = 1, float height = 1, 
        const vfND& position = vflt({0, 0}), 
        const vfND& alignment = vflt({0.5, 0.5})
    );
    GeoRect(float absval, bool unused);
};