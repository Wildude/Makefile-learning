#pragma once
#include <Geometry.hpp>
class GeoGrid : public Geometry {
    public:
    GeoGrid(float size = 10, int divisions = 10, 
        vflt gridColor = {0.5f, 0.5f, 0.5f}, 
        vflt centerColor = {0.8f, 0.8f, 0.8f}
        );
};
