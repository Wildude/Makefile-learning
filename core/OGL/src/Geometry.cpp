#include <Geometry.hpp>
#include <Basic.hpp>
const std::unordered_map<std::string, Attribute>& Geometry::getAttributes() const {
    return attributes;
}
std::unordered_map<std::string, Attribute>& Geometry::getAttributes(){
    return attributes;
}
short Geometry::getVertexCount() const {
    return vertexCount;
}
//
Geometry::Geometry(short vcount ): Object3D(OBJ_GEO), vertexCount(vcount){
    //cout << " vertexcount: " << vertexCount << endl;
}
void Geometry::addAttribute(const std::string& type, 
const std::string& variable, const std::vector<float>& data){
    attributes[variable] = Attribute(type, data);
}
void Geometry::applyMatrix(const MatrixfND& matrix, bool local) {
    Object3D::applyMatrix(matrix, local);
    // extract the rotation submatrix
    //MatrixfND rotationMatrix = matrix.minor(3,3);
    // update vertex normal data
    vflt oldVertexNormalData = 
    attributes.at("vertexNormal").getData();
    std::vector<vflt> oldVertexNormalList = unflatten<float>(oldVertexNormalData, 3);
    std::vector<vflt> newVertexNormalList;
    for (vflt& oldNormal : oldVertexNormalList){
        vflt newNormal = (matrix * vfND(oldNormal)).getData();
        newVertexNormalList.push_back(newNormal);
    }
    vflt newVertexNormalData = flatten<float>(newVertexNormalList);
    attributes.at("vertexNormal").getData() = newVertexNormalData;
    attributes.at("vertexNormal").uploadData();
    // update face normal data
    vflt oldFaceNormalData = attributes.at("faceNormal").getData();
    std::vector<vflt> oldFaceNormalList = unflatten<float>(oldFaceNormalData, 3);
    std::vector<vflt> newFaceNormalList;
    for (vflt& oldNormal : oldFaceNormalList){
        vflt newNormal = (matrix * vfND(oldNormal)).getData();
        newFaceNormalList.push_back(newNormal);
    }
    vflt newFaceNormalData = flatten<float>(newFaceNormalList);
    attributes.at("faceNormal").getData() = newFaceNormalData;
    attributes.at("faceNormal").uploadData();
}
Geometry::~Geometry(){
    attributes.clear();
}