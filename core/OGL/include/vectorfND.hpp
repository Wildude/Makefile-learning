// vector float/double classes
#pragma once
#include <Basic.hpp>
typedef std::vector<float> vflt;
class vectorfND {
    vflt data;
    public:
    typedef vectorfND vfND;
    //
    const vfND& operator=(float other);
    const vfND& operator=(const vflt& data_);
    const vfND& operator=(const vfND& other);
    const float& operator[](int index) const;
    float& operator[](int index);
    vectorfND(int size = 1, float values = 0);
    vectorfND(const vflt& data_) ;
    vflt& getData();
    const vflt& getData() const;
    int size() const;
    //
    /*inline*/ void resize(int size, float val = 0);
    /*inline*/ void clear();
    vfND operator*(float scalar) const;
    vfND operator/(float scalar) const;
    vfND operator+(const vfND& other) const;
    vfND operator-(const vfND& other) const;
    const vfND& operator+=(const vfND& other);
    const vfND& operator-=(const vfND& other);
    const vfND& operator*=(float scalar);
    const vfND& operator/=(float scalar);
    // cross product (only for 3D vectors)
    vfND cross(const vfND& other) const;
    // dot product
    float operator*(const vfND& other) const;
    float operator*(const vflt& vec) const;
    // norm (magnitude)
    float norm() const;
    // magnitude setter
    /*inline*/ void setNorm(float size);
    /*inline*/ void normalize();
    friend std::ostream& operator<<(std::ostream&, const vfND&);
    // Calculate the normal vector of the triangle formed by P0, P1, and P2
    // lines are P01 and P02
    static vfND calcNormal(const vfND& P0, const vfND& P1, const vfND& P2);
};
typedef vectorfND vfND;