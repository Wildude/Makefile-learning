#include <vectorfND.hpp>
const vfND& vfND::operator=(float other) {
    data.clear();
    data.push_back(other);
    return *this;
}
const vfND& vfND::operator=(const vflt& data_) {
    if(&data == &data_) return *this; // self-assignment check
    data = data_;
    return *this;
}
const vfND& vfND::operator=(const vfND& other) {
    if(this == &other) return *this; // self-assignment check
    data = other.data;
    return *this;
}
const float& vfND::operator[](int index) const {
    return data[index];
}
float& vfND::operator[](int index) {
    return data[index];
}
vfND::vectorfND(int size , float values ){
    data.resize(size, values);
}
vfND::vectorfND(const vflt& data_) : data(data_) {}
vflt& vfND::getData() {
    return data;
}
const vflt& vfND::getData() const {
    return data;
}
int vfND::size() const {
    return data.size();
}
//
 void vfND::resize(int size, float val ){
    data.resize(size, val);
}
 void vfND::clear(){
    data.clear();
}
vfND vfND::operator*(float scalar) const {
    vfND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] * scalar;
    }
    return result;
}
vfND vfND::operator/(float scalar) const {
    vfND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] / scalar;
    }
    return result;
}
vfND vfND::operator+(const vfND& other) const {
    vfND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] + other.data[i];
    }
    return result;
}
vfND vfND::operator-(const vfND& other) const {
    vfND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] - other.data[i];
    }
    return result;
}
const vfND& vfND::operator+=(const vfND& other) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] += other.data[i];
    }
    return *this;
}
const vfND& vfND::operator-=(const vfND& other) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] -= other.data[i];
    }
    return *this;
}
const vfND& vfND::operator*=(float scalar) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] *= scalar;
    }
    return *this;
}
const vfND& vfND::operator/=(float scalar) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] /= scalar;
    }
    return *this;
}
// cross product (only for 3D vectors)
vfND vfND::cross(const vfND& other) const {
    if(other.data.size() == 3 && data.size() == 3){
        vfND result;
        result.data.resize(3);
        result.data[0] = data[1] * other.data[2] - data[2] * other.data[1];
        result.data[1] = data[2] * other.data[0] - data[0] * other.data[2];
        result.data[2] = data[0] * other.data[1] - data[1] * other.data[0];
        return result;
    } else {
        std::string message;
        if(other.data.size() != 3){
            message += " vec2 error";
        }
        if(data.size() != 3){
            message += " vec1 error";
        }
        throw std::invalid_argument("Cross product is only defined for 3D vectors:" + message);
    }
}

// dot product
float vfND::operator*(const vfND& other) const {
    float result = 0;
    for(size_t i = 0; i < data.size(); i++) {
        result += data[i] * other.data[i];
    }
    return result;
}
float vfND::operator*(const vflt& vec) const {
    float result = 0;
    for(size_t i = 0; i < data.size(); i++) {
        result += data[i] * vec[i];
    }
    return result;
}
// norm (magnitude)
float vfND::norm() const {
    float sum = 0;
    for(float val : data) {
        sum += val * val;
    }
    return sqrt(sum);
}
// magnitude setter
 void vfND::setNorm(float size){
    *this *= size / norm();
}
 void vfND::normalize(){
    setNorm(1.0f);
}
vfND vfND::calcNormal(const vfND& P0, const vfND& P1, const vfND& P2){
    vfND edge1 = P1 - P0;
    vfND edge2 = P2 - P0;
    vfND normal = edge1.cross(edge2);
    normal.normalize(); // Normalize the normal vector
    return normal;
}
std::ostream& operator<<(std::ostream& os, const vfND& vec){
    if(!vec.size()){
        os << "NULL";
        return os;
    }
    for(float elt : vec.data){
        os << ' ' << elt;
    }
    return os;
}