#include <MatrixFunctions.hpp>
MatrixfND MatrixFunctions::IdentityND(int size){
    MatrixfND result(size, size);
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            result[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
    return result;
}
MatrixfND MatrixFunctions::scaler3D(float x, float y, float z){
    MatrixfND result(3, 3);
    result[0][0] = x; result[0][1] = 0; result[0][2] = 0;
    result[1][0] = 0; result[1][1] = y; result[1][2] = 0;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = z;
    return result;
}
MatrixfND MatrixFunctions::scaler4D(float x, float y, float z){
    MatrixfND result(4, 4);
    result[0][0] = x; result[0][1] = 0; result[0][2] = 0; result[0][3] = 0;
    result[1][0] = 0; result[1][1] = y; result[1][2] = 0; result[1][3] = 0;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = z; result[2][3] = 0;
    result[3][0] = 0; result[3][1] = 0; result[3][2] = 0; result[3][3] = 1;
    return result;
}
MatrixfND MatrixFunctions::scaler2D(float x, float y){
    MatrixfND result(2, 2);
    result[0][0] = x; result[0][1] = 0;
    result[1][0] = 0; result[1][1] = y;
    return result;
}
MatrixfND MatrixFunctions::rotationX(float angle){
    MatrixfND result(4, 4);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = 1; result[0][1] = 0;    result[0][2] = 0;     result[0][3] = 0;
    result[1][0] = 0; result[1][1] = cosA; result[1][2] = -sinA; result[1][3] = 0;
    result[2][0] = 0; result[2][1] = sinA; result[2][2] = cosA;  result[2][3] = 0;
    result[3][0] = 0; result[3][1] = 0;    result[3][2] = 0;     result[3][3] = 1;
    return result;
}
MatrixfND MatrixFunctions::rotationY(float angle){
    MatrixfND result(4, 4);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = cosA;  result[0][1] = 0; result[0][2] = sinA;  result[0][3] = 0;
    result[1][0] = 0;     result[1][1] = 1; result[1][2] = 0;     result[1][3] = 0;
    result[2][0] = -sinA; result[2][1] = 0; result[2][2] = cosA;  result[2][3] = 0;
    result[3][0] = 0;     result[3][1] = 0; result[3][2] = 0;     result[3][3] = 1;
    return result;
}
MatrixfND MatrixFunctions::rotationZ(float angle){
    MatrixfND result(4, 4);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = cosA;  result[0][1] = -sinA;  result[0][2] = 0;  result[0][3] = 0;
    result[1][0] = sinA;  result[1][1] = cosA;   result[1][2] = 0;  result[1][3] = 0;
    result[2][0] = 0;     result[2][1] = 0;      result[2][2] = 1;  result[2][3] = 0;
    result[3][0] = 0;     result[3][1] = 0;      result[3][2] = 0;  result[3][3] = 1;
    return result;
}
//
MatrixfND MatrixFunctions::rotationX4(float angle){
    MatrixfND result(3, 3);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = 1; result[0][1] = 0;       result[0][2] = 0;
    result[1][0] = 0; result[1][1] = cosA;    result[1][2] = -sinA;
    result[2][0] = 0; result[2][1] = sinA;    result[2][2] = cosA;
    return result;
}
MatrixfND MatrixFunctions::rotationY4(float angle){
    MatrixfND result(3, 3);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = cosA;    result[0][1] = 0; result[0][2] = sinA;
    result[1][0] = 0;       result[1][1] = 1; result[1][2] = 0;
    result[2][0] = -sinA;   result[2][1] = 0; result[2][2] = cosA;
    return result;
}
MatrixfND MatrixFunctions::rotationZ4(float angle){
    MatrixfND result(3, 3);
    float cosA = cos(angle);
    float sinA = sin(angle);
    result[0][0] = cosA;    result[0][1] = -sinA;   result[0][2] = 0;
    result[1][0] = sinA;    result[1][1] = cosA;    result[1][2] = 0;
    result[2][0] = 0;       result[2][1] = 0;       result[2][2] = 1;
    return result;
}
//
MatrixfND MatrixFunctions::translation3D(float x, float y, float z){
    MatrixfND result(4, 4);
    result[0][0] = 1; result[0][1] = 0; result[0][2] = 0; result[0][3] = x;
    result[1][0] = 0; result[1][1] = 1; result[1][2] = 0; result[1][3] = y;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = 1; result[2][3] = z;
    result[3][0] = 0; result[3][1] = 0; result[3][2] = 0; result[3][3] = 1;
    return result;
}
MatrixfND MatrixFunctions::translation2D(float x, float y){
    MatrixfND result(3, 3);
    result[0][0] = 1; result[0][1] = 0; result[0][2] = x;
    result[1][0] = 0; result[1][1] = 1; result[1][2] = y;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = 1;
    return result;
}
/* persepective projection: 
* n - near distance
* f - far distance
* r - aspect ratio
* a - angle of view
*/
MatrixfND MatrixFunctions::perspectiveProjection(float a, float r, float n, float f){
    MatrixfND result(4, 4);
    float d = 1/tan(to_rad(a) / 2.0f);
    result[0][0] = d/r; result[0][1] = 0; result[0][2] = 0;           result[0][3] = 0;
    result[1][0] = 0;   result[1][1] = d; result[1][2] = 0;           result[1][3] = 0;
    result[2][0] = 0;   result[2][1] = 0; result[2][2] = (n+f)/(n-f); result[2][3] = (2*f*n)/(n-f);
    result[3][0] = 0;   result[3][1] = 0; result[3][2] = -1;          result[3][3] = 0;
    return result;
}
/* orthographic projection:
* l - left
* r - right
* b - bottom
* t - top
* n - near distance
* f - far distance
*/
MatrixfND MatrixFunctions::orthographicProjection(float l, float r, float b, float t, float n, float f){
    MatrixfND result(4, 4);
    result[0][0] = 2/(r-l); result[0][1] = 0;       result[0][2] = 0;        result[0][3] = (r+l)/(l-r);
    result[1][0] = 0;       result[1][1] = 2/(t-b); result[1][2] = 0;        result[1][3] = (t+b)/(b-t);
    result[2][0] = 0;       result[2][1] = 0;       result[2][2] = 2/(n-f); result[2][3] = (f+n)/(n-f);
    result[3][0] = 0;       result[3][1] = 0;       result[3][2] = 0;        result[3][3] = 1;
    return result;
}
MatrixfND MatrixFunctions::lookAt(const vfND& position, const vfND& target){
    vfND worldUP({0.0f, 1.0f, 0.0f}),
    forward = target - position,
    right = forward.cross(worldUP);
    // if forward and worldUP are parallel
    // right vector is zero;
    // fix by perturbing worldUP vector a bit
    if(right.norm() < 0.001){
        vfND offset({0.001, 0, 0});
        right = forward.cross(worldUP + offset);
    }
    vfND up = right.cross(forward);
    // all vectors should have length 1
    forward.normalize();
    right.normalize();
    up.normalize();
    // the vectors are shorter than the matrix dimensions,
    // so the last matrix column entry has default value 0
    // only needs to be adjusted in the last matrix column
    MatrixfND result(4, 4);
    result.setCol(0, right);
    result.setCol(1, up);
    forward *= -1;
    result.setCol(2, forward);
    result.setCol(3, position);
    result.getData()[3][3] = 1;
    return result;
}
/*
* 
* 
* 
* 
* 
* 
* 
* 
* 
* 
* 
*/
Matrix_dND MatrixFunctions::scaler_d3D(double x, double y, double z){
    Matrix_dND result(3, 3);
    result[0][0] = x; result[0][1] = 0; result[0][2] = 0;
    result[1][0] = 0; result[1][1] = y; result[1][2] = 0;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = z;
    return result;
}
Matrix_dND MatrixFunctions::scaler2D(double x, double y){
    Matrix_dND result(2, 2);
    result[0][0] = x; result[0][1] = 0;
    result[1][0] = 0; result[1][1] = y;
    return result;
}
Matrix_dND MatrixFunctions::rotation_dX(double angle){
    Matrix_dND result(3, 3);
    double cosA = cos(angle);
    double sinA = sin(angle);
    result[0][0] = 1; result[0][1] = 0;       result[0][2] = 0;
    result[1][0] = 0; result[1][1] = cosA;    result[1][2] = -sinA;
    result[2][0] = 0; result[2][1] = sinA;    result[2][2] = cosA;
    return result;
}
Matrix_dND MatrixFunctions::rotation_dY(double angle){
    Matrix_dND result(3, 3);
    double cosA = cos(angle);
    double sinA = sin(angle);
    result[0][0] = cosA;    result[0][1] = 0; result[0][2] = sinA;
    result[1][0] = 0;       result[1][1] = 1; result[1][2] = 0;
    result[2][0] = -sinA;   result[2][1] = 0; result[2][2] = cosA;
    return result;
}
Matrix_dND MatrixFunctions::rotation_dZ(double angle){
    Matrix_dND result(3, 3);
    double cosA = cos(angle);
    double sinA = sin(angle);
    result[0][0] = cosA;    result[0][1] = -sinA;   result[0][2] = 0;
    result[1][0] = sinA;    result[1][1] = cosA;    result[1][2] = 0;
    result[2][0] = 0;       result[2][1] = 0;       result[2][2] = 1;
    return result;
}
Matrix_dND MatrixFunctions::translation_d3D(double x, double y, double z){
    Matrix_dND result(4, 4);
    result[0][0] = 1; result[0][1] = 0; result[0][2] = 0; result[0][3] = x;
    result[1][0] = 0; result[1][1] = 1; result[1][2] = 0; result[1][3] = y;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = 1; result[2][3] = z;
    result[3][0] = 0; result[3][1] = 0; result[3][2] = 0; result[3][3] = 1;
    return result;
}
Matrix_dND MatrixFunctions::translation_d2D(double x, double y){
    Matrix_dND result(3, 3);
    result[0][0] = 1; result[0][1] = 0; result[0][2] = x;
    result[1][0] = 0; result[1][1] = 1; result[1][2] = y;
    result[2][0] = 0; result[2][1] = 0; result[2][2] = 1;
    return result;
}
/* persepective projection: 
* n - near distance
* f - far distance
* r - aspect ratio
* a - angle of view
*/
Matrix_dND MatrixFunctions::perspectiveProjection_d(double a, double r, double n, double f){
    Matrix_dND result(4, 4);
    double d = 1/tan(a / 2.0);
    result[0][0] = d/r; result[0][1] = 0; result[0][2] = 0;           result[0][3] = 0;
    result[1][0] = 0;   result[1][1] = d; result[1][2] = 0;           result[1][3] = 0;
    result[2][0] = 0;   result[2][1] = 0; result[2][2] = (n+f)/(n-f); result[2][3] = (2*f*n)/(n-f);
    result[3][0] = 0;   result[3][1] = 0; result[3][2] = -1;          result[3][3] = 0;
    return result;
}
/* orthographic projection:
* l - left
* r - right
* b - bottom
* t - top
* n - near distance
* f - far distance
*/
Matrix_dND MatrixFunctions::orthographicProjection_d(double l, double r, double b, double t, double n, double f){
    Matrix_dND result(4, 4);
    result[0][0] = 2/(r-l); result[0][1] = 0;       result[0][2] = 0;        result[0][3] = -(r+l)/(r-l);
    result[1][0] = 0;       result[1][1] = 2/(t-b); result[1][2] = 0;        result[1][3] = -(t+b)/(t-b);
    result[2][0] = 0;       result[2][1] = 0;       result[2][2] = -2/(f-n); result[2][3] = -(f+n)/(f-n);
    result[3][0] = 0;       result[3][1] = 0;       result[3][2] = 0;        result[3][3] = 1;
    return result;
}
