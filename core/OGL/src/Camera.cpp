#include <Camera.hpp>
const MatrixfND& Camera::getView() const{
    return viewMatrix;
}
MatrixfND& Camera::getView(){
    return viewMatrix;
}
const MatrixfND& Camera::getProjection() const{
    return projectionMatrix;
}
MatrixfND& Camera::getProjection(){
    return projectionMatrix;
}
void Camera::setOrthographic(float left, float right, float bottom, float top, float near, float far){
    projectionMatrix = Matf::orthographicProjection(left, right, bottom, top, near, far);
}
void Camera::setPerspective(float fov , float ar , float near , float far ){
    projectionMatrix = Matf::perspectiveProjection(fov, ar, near, far);
}
//
bool Camera::operator==(const Camera& other){
    if(this == &other)return true;
    else return false;
}
//
Camera::Camera(): Object3D(OBJ_CAMERA), viewMatrix(Matf::IdentityND(4)), 
projectionMatrix(Matf::perspectiveProjection(60, 1, 0.1, 1000)){
    /*
    cout << " View matrix: \n";
    cout << viewMatrix << endl;
    cout << " Projection matrix: \n";
    cout << projectionMatrix << endl;
    */
}
Camera::Camera(float Fov, float aspect, float near, float far): Object3D(OBJ_CAMERA), viewMatrix(Matf::IdentityND(4)), 
projectionMatrix(Matf::perspectiveProjection(Fov, aspect, near, far)){}
void Camera::updateView(){
    viewMatrix = getWorldMatrix().inverse();
}  