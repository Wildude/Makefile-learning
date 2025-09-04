#include <rectangleGeometry.hpp>
#include <Basic.hpp>
GeoRect::GeoRect(float width , float height , 
    const vfND& position, 
    const vfND& alignment
): Geometry(6) {
    // rectangle alignment coords
    float x = position[0], y = position[1],
    a = alignment[0], b = alignment[1];
    // position coords
    vflt P0({x + (-a) * width, y + (-b) * height, 0});
    vflt P1({x + (1 - a) * width, y + (-b) * height, 0});
    vflt P2({x + (-a) * width, y + (1 - b) * height, 0});
    vflt P3({x + (1 - a) * width, y + (1 - b) * height, 0});
    // color coords
    vflt C0({1.0f, 1.0f, 1.0f});
    vflt C1({1.0f, 0.0f, 0.0f});
    vflt C2({0.0f, 1.0f, 0.0f});
    vflt C3({0.0f, 0.0f, 1.0f});
    // texture coords
    vflt T0 = {0, 0};
    vflt T1 = {1, 0};
    vflt T2 = {0, 1};
    vflt T3 = {1, 1};
    // normal vectors
    vflt N0 = {0, 0, 1};
    std::vector<vflt> positionList = {P0,P1,P3, P0,P3,P2};
    vflt positionData = flatten<float>(positionList);
    std::vector<vflt> colorList = {C0,C1,C3, C0,C3,C2};
    vflt colorData = flatten<float>(colorList);
    std::vector<vflt> uvList = {T0,T1,T3, T0,T3,T2};
    vflt uvData = flatten<float>(uvList);
    std::vector<vflt> normalList = {N0,N0,N0, N0,N0,N0};
    vflt normalData = flatten<float>(normalList);
    addAttribute("vec3", "vertexPosition", positionData);
    addAttribute("vec3", "vertexColor", colorData);
    addAttribute("vec2", "vertexUV", uvData);
    addAttribute("vec3", "vertexNormal", normalData);
    addAttribute("vec3", "faceNormal", normalData);
}
GeoRect::GeoRect(float absval, bool unused): Geometry(6){
    // position set
    vflt P0({-absval, -absval});
    vflt P1({ absval, -absval});
    vflt P2({-absval,  absval});
    vflt P3({ absval,  absval});
    // texture coords
    vflt T0 = {0, 0};
    vflt T1 = {1, 0};
    vflt T2 = {0, 1};
    vflt T3 = {1, 1};

    std::vector<vflt> positionList = {P0,P1,P3, P0,P3,P2};
    vflt positionData = flatten<float>(positionList);

    std::vector<vflt> uvList = {T0,T1,T3, T0,T3,T2};
    vflt uvData = flatten<float>(uvList);

    addAttribute("vec2", "vertexPosition", positionData);
    addAttribute("vec2", "vertexUV", uvData);
}