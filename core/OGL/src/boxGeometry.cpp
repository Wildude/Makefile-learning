#include <boxGeometry.hpp>
GeoBox::GeoBox(float width , float height , float depth ): Geometry(36){
    // corners of a cube
    vflt P0({-width/2, -height/2, -depth/2});
    vflt P1({ width/2, -height/2, -depth/2});
    vflt P2({-width/2,  height/2, -depth/2});
    vflt P3({ width/2,  height/2, -depth/2});
    vflt P4({-width/2, -height/2,  depth/2});
    vflt P5({ width/2, -height/2,  depth/2});
    vflt P6({-width/2,  height/2,  depth/2});
    vflt P7({ width/2,  height/2,  depth/2});
    // colors for faces in order: x+, x-, y+, y-, z+, z
    vflt C1({1.0f, 0.5f, 0.5f});
    vflt C2({0.5f, 0.0f, 0.0f});
    vflt C3({0.5f, 1.0f, 0.5f});
    vflt C4({0.0f, 0.5f, 0.0f});
    vflt C5({0.5f, 0.5f, 1.0f});
    vflt C6({0.0f, 0.0f, 0.5f});
    // texture coordinates
    vflt T0({0,0});
    vflt T1({1,0});
    vflt T2({0,1});
    vflt T3({1,1});
    // normal vectors for x+, x-, y+, y-, z+, z
    vflt N1 = { 1,  0,  0};
    vflt N2 = {-1,  0,  0};
    vflt N3 = { 0,  1,  0};
    vflt N4 = { 0, -1,  0};
    vflt N5 = { 0,  0,  1};
    vflt N6 = { 0,  0, -1};
    
    
    std::vector<vflt> positionList = {
    P5,P1,P3,P5,P3,P7, P0,P4,P6,P0,P6,P2,
    P6,P7,P3,P6,P3,P2, P0,P1,P5,P0,P5,P4,
    P4,P5,P7,P4,P7,P6, P1,P0,P2,P1,P2,P3};

    vflt positionData = flatten(positionList);
    std::vector<vflt> colorList = {
    C1,C1,C1,C1,C1,C1, C2,C2,C2,C2,C2,C2,
    C3,C3,C3,C3,C3,C3, C4,C4,C4,C4,C4,C4,
    C5,C5,C5,C5,C5,C5, C6,C6,C6,C6,C6,C6};
    vflt colorData = flatten(colorList);

    std::vector<vflt> uvList = {
    T0,T1,T3,T0,T3,T2, T0,T1,T3,T0,T3,T2,
    T0,T1,T3,T0,T3,T2, T0,T1,T3,T0,T3,T2,
    T0,T1,T3,T0,T3,T2, T0,T1,T3,T0,T3,T2};
    vflt uvData = flatten(uvList);

    std::vector<vflt> normalList = {
    N1,N1,N1,N1,N1,N1, N2,N2,N2,N2,N2,N2,
    N3,N3,N3,N3,N3,N3, N4,N4,N4,N4,N4,N4,
    N5,N5,N5,N5,N5,N5, N6,N6,N6,N6,N6,N6  };
    vflt normalData = flatten(normalList);

    addAttribute("vec3", "vertexPosition", positionData);
    addAttribute("vec3", "vertexColor", colorData);
    addAttribute("vec2", "vertexUV", uvData);
    addAttribute("vec3", "vertexNormal", normalData);
    addAttribute("vec3", "faceNormal", normalData);
}