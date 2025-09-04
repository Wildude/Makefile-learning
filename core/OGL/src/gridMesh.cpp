#include <gridMesh.hpp>
MeshGrid::MeshGrid(float size , int divisions , 
    vflt gridColor , 
    vflt centerColor , int lineWidth 
): Mesh(new GeoGrid(size, divisions, gridColor, centerColor), new LineMaterial()){
    matObject->getUniforms("useVertexColors").getData() = vflt({1, 0});
    matObject->getRenderSettings("lineWidth").getSettingValue() = lineWidth;
}
MeshGrid::~MeshGrid(){
    delete geoObject;
    delete matObject;
}