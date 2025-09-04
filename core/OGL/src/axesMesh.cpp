#include <axesMesh.hpp>
MeshAxes::MeshAxes(float axisLength, int lineWidth): 
Mesh(new GeoAxes(axisLength), new LineMaterial()){
    matObject->getUniforms("useVertexColors").getData() = vflt({1, 0});
    matObject->getRenderSettings("lineWidth").getSettingValue() = lineWidth;
}
MeshAxes::~MeshAxes(){
    delete geoObject;
    delete matObject;
}