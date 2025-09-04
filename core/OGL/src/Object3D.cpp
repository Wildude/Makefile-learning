#include <Object3D.hpp>
void Object3D::setType(ObjType tp){
    type = tp;
}
std::vector<Object3D*>& Object3D::getChildren(){
    return children;
}
ObjType Object3D::getType() const {
    return type;
}
const char* Object3D::getOBJType(){
    switch(type){
        case OBJ_BASE: return "OBJ_BASE";
        case OBJ_CAMERA: return "OBJ_CAMERA";
        case OBJ_GEO: return "OBJ_GEO";
        case OBJ_MESH: return "OBJ_MESH";
        case OBJ_LIGHT: return "OBJ_LIGHT";
        default: return "OBJ_UNKOWN";
    }
}
//
Object3D::Object3D(ObjType otype ): transform(Matf::IdentityND(4)), parent(NULL), type(otype) {
    /*
    cout << "Object " << (
    type == OBJ_BASE ? "Base" : 
    type == OBJ_CAMERA ? "camera" :
    type == OBJ_GEO ? "geometry" : 
    type == OBJ_MESH ? "mesh" :
    type == OBJ_LIGHT ? "light" : "Base" 
    ) << endl;
    cout << " Transform: \n" << transform << endl;
    */
}
const Object3D& Object3D::operator=(const Object3D& other){
    if(this == &other)return *this;
    transform = other.transform;
    parent = other.parent;
    children = other.children;
    type = other.type;
    return *this;
}
Object3D::Object3D(const Object3D& other){
    transform = other.transform;
    parent = other.parent;
    children = other.children;
    type = other.type;
}
Object3D::Object3D(const MatrixfND& transform_, Object3D* parent_ ): 
transform(transform_), parent(parent_), type(OBJ_BASE) {}
//
void Object3D::setParent(Object3D& parent_){
    parent = &parent_;
}
void Object3D::setParent(Object3D* parent_){
    parent = parent_;
}
void Object3D::add(Object3D& child){
    children.push_back(&child);
    child.parent = this;
}
void Object3D::add(Object3D* child){
    children.push_back(child);
    child->parent = this;
}
void Object3D::remove(Object3D* child){
    auto it = std::find(children.begin(), children.end(), child);
    if(it != children.end()) {
        children.erase(it);
        child->parent = NULL;
    }
}
void Object3D::remove(Object3D& child){
    auto it = std::find(children.begin(), children.end(), &child);
    if(it != children.end()) {
        children.erase(it);
        child.parent = NULL;
    }
}
MatrixfND Object3D::getWorldMatrix() const{
    if(parent) {
        return parent->getWorldMatrix() * transform;
    }
    return transform;
}
MatrixfND Object3D::getLocalMatrix() const {
    return transform;
}
std::vector<Object3D*> Object3D::getDescendentList(){
    std::vector<Object3D*> descendentList;
    std::queue<Object3D*> nodesToProcess;
    nodesToProcess.push(this);
    int counter = 0;
    while(nodesToProcess.size() > 0){
        Object3D* node = nodesToProcess.front();
        nodesToProcess.pop();
        descendentList.push_back(node);
        for(Object3D* child : node->children){
            nodesToProcess.push(child);
        }
        counter++;
    }
    return descendentList;
}
void Object3D::applyMatrix(const MatrixfND& mat, bool local){
    if(local)
    transform *= mat;
    else
    transform = mat * transform;
}
 void Object3D::translate(float x, float y, float z, bool local){
    applyMatrix(Matf::translation3D(x, y, z), local);
}
//
 void Object3D::rotateX(float angle, bool local){
    applyMatrix(Matf::rotationX(angle), local);
}
 void Object3D::rotateY(float angle, bool local){
    applyMatrix(Matf::rotationY(angle), local);
}
 void Object3D::rotateZ(float angle, bool local){
    applyMatrix(Matf::rotationZ(angle), local);
}
//
void Object3D::setLocalPosition(const vfND& pos){
    if(pos.size() != 3)return;
    transform[0][3] = pos[0];
    transform[1][3] = pos[1];
    transform[2][3] = pos[2];
}
 void Object3D::scale(float s, bool local){
    applyMatrix(Matf::scaler4D(s, s, s), local);
}
 void Object3D::lookAt(const vfND& target){
    transform = MatrixFunctions::lookAt(getWorldPosition(), target);
}
 void Object3D::setDirection(const vfND& direction){
    vfND position = getLocalPosition();
    vfND targetPosition = position + direction;
    lookAt(targetPosition);
}
//
vfND Object3D::getLocalPosition() const {
    vfND position(transform.lastCol());
    position.getData().pop_back();
    return position;
}
vfND Object3D::getWorldPosition() const {
    vfND wPosition(getWorldMatrix().lastCol());
    wPosition.getData().pop_back();
    return wPosition;
} 
 MatrixfND Object3D::getRotationMatrix() const {
    return transform.minor(3, 3);
} 
 vfND Object3D::getDirection() const {
    vfND forward(vflt({0, 0, -1}));
    return getRotationMatrix() * forward;
}
 const MatrixfND& Object3D::getTransform() const {
    return transform;
}
 MatrixfND& Object3D::getTransform() {
    return transform;
}