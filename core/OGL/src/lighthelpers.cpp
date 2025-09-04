#include <lighthelpers.hpp>
MeshDlight::MeshDlight(const DirectionalLight& light): MeshGrid(1, 4, light.color, {1, 1, 1}, 1){
    Geometry line(2);
    vflt posData = {0,0,0, 0,0,-10};
    line.addAttribute("vec3", "vertexPosition", posData);
    vflt colData = {1,1,0, 0,0,0};
    line.addAttribute("vec3", "vertexColor", colData);
    //geoObject->merge(line);
}
MeshPlight::MeshPlight(const PointLight& light, float size, int lineWidth): 
Mesh(new GeoSphere(size, 4, 2), new SurfaceMaterial()){
    matObject->getUniforms("baseColor").getData() = light.color;
    matObject->getRenderSettings("wireframe").getSettingValue() = true;
    matObject->getRenderSettings("cullFace").getSettingValue() = false;
    matObject->getRenderSettings("lineWidth").getSettingValue() = lineWidth;
}
MeshPlight::~MeshPlight(){
    delete geoObject;
    delete matObject;
}