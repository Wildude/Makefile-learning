#pragma once
#include <MatrixfND.hpp>
#include <Matrix_dND.hpp>
namespace MatrixFunctions{
    MatrixfND IdentityND(int size);
    MatrixfND scaler3D(float x, float y, float z);
    MatrixfND scaler4D(float x, float y, float z);
    MatrixfND scaler2D(float x, float y);
    MatrixfND rotationX(float angle);
    MatrixfND rotationY(float angle);
    MatrixfND rotationZ(float angle);
    //
    MatrixfND rotationX4(float angle);
    MatrixfND rotationY4(float angle);
    MatrixfND rotationZ4(float angle);
    //
    MatrixfND translation3D(float x, float y, float z);
    MatrixfND translation2D(float x, float y);
    /* persepective projection: 
    * n - near distance
    * f - far distance
    * r - aspect ratio
    * a - angle of view
    */
    MatrixfND perspectiveProjection(float a, float r, float n, float f);
    /* orthographic projection:
    * l - left
    * r - right
    * b - bottom
    * t - top
    * n - near distance
    * f - far distance
    */
    MatrixfND orthographicProjection(float l, float r, float b, float t, float n, float f);
    MatrixfND lookAt(const vfND& position, const vfND& target);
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
    Matrix_dND scaler_d3D(double x, double y, double z);
    Matrix_dND scaler2D(double x, double y);
    Matrix_dND rotation_dX(double angle);
    Matrix_dND rotation_dY(double angle);
    Matrix_dND rotation_dZ(double angle);
    Matrix_dND translation_d3D(double x, double y, double z);
    Matrix_dND translation_d2D(double x, double y);
    /* persepective projection: 
    * n - near distance
    * f - far distance
    * r - aspect ratio
    * a - angle of view
    */
    Matrix_dND perspectiveProjection_d(double a, double r, double n, double f);
    /* orthographic projection:
    * l - left
    * r - right
    * b - bottom
    * t - top
    * n - near distance
    * f - far distance
    */
    Matrix_dND orthographicProjection_d(double l, double r, double b, double t, double n, double f);
}
