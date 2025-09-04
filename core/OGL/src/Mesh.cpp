#include <Mesh.hpp>
bool Mesh::getVisible() const {
    return visible;
}
GLuint Mesh::getVAOref() const {
    return vaoRef;
}
Material* Mesh::getMaterial(){
    return matObject;
}
Geometry* Mesh::getGeometry(){
    return geoObject;
}
const Material* Mesh::getMaterial() const {
    return matObject;
}
const Geometry* Mesh::getGeometry() const {
    return geoObject;
}
//
const Mesh& Mesh::operator=(const Mesh& other){
    if(this == &other)return *this;
    Object3D::operator=(static_cast<Object3D>(other));
    geoObject = other.geoObject;
    matObject = other.matObject;
    visible = other.visible;
    vaoRef = other.vaoRef;
    deleter = other.deleter;
    return *this;
}
Mesh::Mesh(const Mesh& other): Object3D(static_cast<Object3D>(other)){
    geoObject = other.geoObject;
    matObject = other.matObject;
    visible = other.visible;
    vaoRef = other.vaoRef;
    deleter = other.deleter;
}
Mesh::Mesh(): Object3D(OBJ_MESH), geoObject(NULL), matObject(NULL), visible(true) {}
Mesh::Mesh(Geometry* geo, Material* mat): Object3D(OBJ_MESH), geoObject(geo), matObject(mat), visible(true){
    OGL::crtVAO(vaoRef);
    OGL::bindVAO(vaoRef);
    // associate all attributes in geometry object with the shader program in material object
    for(auto& pair : geoObject->getAttributes()){
        pair.second.associate(matObject->getProgramRef(), pair.first.c_str());
    }
    OGL::bindVAO(0);
}
Mesh::Mesh(Geometry& geo, Material& mat): Object3D(OBJ_MESH), geoObject(&geo), matObject(&mat), visible(true){
    OGL::crtVAO(vaoRef);
    OGL::bindVAO(vaoRef);
    // associate all attributes in geometry object with the shader program in material object
    for(auto& pair : geoObject->getAttributes()){
        pair.second.associate(matObject->getProgramRef(), pair.first.c_str());
    }
    OGL::bindVAO(0);
}
Mesh::Mesh(const Geometry& geo, const Material& mat, bool unused): Mesh(new Geometry(geo), new Material(mat)){
    deleter = true;
}
Mesh::~Mesh(){
    if(deleter){
        delete geoObject;
        delete matObject;
    }
}