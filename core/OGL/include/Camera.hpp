#pragma once
#include <Object3D.hpp>
class Camera : public Object3D{
    MatrixfND viewMatrix, projectionMatrix;
    public:
    //
    const MatrixfND& getView() const;
    MatrixfND& getView();
    const MatrixfND& getProjection() const;
    MatrixfND& getProjection();
    void setOrthographic(float left, float right, float bottom, float top, float near, float far);
    void setPerspective(float fov = 60, float ar = 1, float near = 0.1, float far = 1000);
    //
    bool operator==(const Camera& other);
    //
    Camera();    
    Camera(float Fov, float aspect, float near, float far);    
    void updateView();  
};