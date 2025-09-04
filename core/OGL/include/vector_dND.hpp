#pragma once
#include <Basic.hpp>
class vector_dND {
    std::vector<double> data;
    public:
    typedef vector_dND v_dND;
    //
    const v_dND& operator=(const std::vector<double>& data_);
    const v_dND& operator=(const v_dND& other);
    const double& operator[](int index) const;
    double& operator[](int index);
    vector_dND(int size = 1, double values = 0);
    vector_dND(const std::vector<double>& data_) ;
    std::vector<double>& getData();
    const std::vector<double>& getData() const;
    int size() const;
    //
    /*inline*/ void resize(int size);
    /*inline*/ void clear();
    v_dND operator*(double scalar) const;
    v_dND operator/(double scalar) const;
    v_dND operator+(const v_dND& other) const;
    v_dND operator-(const v_dND& other) const;
    const v_dND& operator+=(const v_dND& other);
    const v_dND& operator-=(const v_dND& other);
    const v_dND& operator*=(double scalar);
    const v_dND& operator/=(double scalar);
    // cross product (only for 3D vectors)
    v_dND cross(const v_dND& other) const;
    
    // dot product
    double operator*(const v_dND& other) const;
    double operator*(const std::vector<double>& vec) const;
    // norm (magnitude)
    double norm() const;
};
typedef vector_dND v_dND;