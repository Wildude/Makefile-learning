#include <axesGeometry.hpp>
GeoAxes::GeoAxes(float axisLength ): Geometry(6){
    std::vector<vflt> positionList = {
        vflt({0, 0, 0}), vflt({axisLength, 0, 0}),
        vflt({0, 0, 0}), vflt({0, axisLength, 0}),
        vflt({0, 0, 0}), vflt({0, 0, axisLength})
    };
    vflt positionData = flatten(positionList);
    std::vector<vflt> colorList = {
        vflt({0.5, 0, 0}), vflt({1, 0.5, 0.5}), // reddish
        vflt({0, 0.5, 0}), vflt({0.5, 1, 0.5}), // greenish
        vflt({0, 0, 0.5}), vflt({0.5, 0.5, 1})  // blueish
    };
    vflt colorData = flatten(colorList);
    addAttribute("vec3", "vertexPosition", positionData);
    addAttribute("vec3", "vertexColor", colorData);
}