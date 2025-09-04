#include <vector_dND.hpp>
const v_dND& v_dND::operator=(const std::vector<double>& data_) {
    if(&data == &data_) return *this; // self-assignment check
    data = data_;
    return *this;
}
const v_dND& v_dND::operator=(const v_dND& other) {
    if(this == &other) return *this; // self-assignment check
    data = other.data;
    return *this;
}
const double& v_dND::operator[](int index) const {
    return data[index];
}
double& v_dND::operator[](int index) {
    return data[index];
}
v_dND::vector_dND(int size , double values ){
    data.resize(size, values);
}
v_dND::vector_dND(const std::vector<double>& data_) : data(data_) {}
std::vector<double>& v_dND::getData() {
    return data;
}
const std::vector<double>& v_dND::getData() const {
    return data;
}
int v_dND::size() const {
    return data.size();
}
//
 void v_dND::resize(int size){
    data.resize(size);
}
 void v_dND::clear(){
    data.clear();
}
v_dND v_dND::operator*(double scalar) const {
    v_dND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] * scalar;
    }
    return result;
}
v_dND v_dND::operator/(double scalar) const {
    v_dND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] / scalar;
    }
    return result;
}
v_dND v_dND::operator+(const v_dND& other) const {
    v_dND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] + other.data[i];
    }
    return result;
}
v_dND v_dND::operator-(const v_dND& other) const {
    v_dND result;
    result.data.resize(data.size());
    for(size_t i = 0; i < data.size(); i++) {
        result.data[i] = data[i] - other.data[i];
    }
    return result;
}
const v_dND& v_dND::operator+=(const v_dND& other) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] += other.data[i];
    }
    return *this;
}
const v_dND& v_dND::operator-=(const v_dND& other) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] -= other.data[i];
    }
    return *this;
}
const v_dND& v_dND::operator*=(double scalar) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] *= scalar;
    }
    return *this;
}
const v_dND& v_dND::operator/=(double scalar) {
    for(size_t i = 0; i < data.size(); i++) {
        data[i] /= scalar;
    }
    return *this;
}
// cross product (only for 3D vectors)
v_dND v_dND::cross(const v_dND& other) const {
    if(other.data.size() == data.size() && data.size() == 3){
        v_dND result;
        result.data.resize(3);
        result.data[0] = data[1] * other.data[2] - data[2] * other.data[1];
        result.data[1] = data[2] * other.data[0] - data[0] * other.data[2];
        result.data[2] = data[0] * other.data[1] - data[1] * other.data[0];
        return result;
    } else {
        std::cout << " Cross product is only defined for 3D vectors:";
        if(other.data.size() != 3){
            std::cout << " vec2 error";
        }
        if(data.size() != 3){
            std::cout << " vec1 error";
        }
        throw std::invalid_argument("\n exception thrown from MatrixfND");
    }
}

// dot product
double v_dND::operator*(const v_dND& other) const {
    double result = 0;
    for(size_t i = 0; i < data.size(); i++) {
        result += data[i] * other.data[i];
    }
    return result;
}
double v_dND::operator*(const std::vector<double>& vec) const {
    double result = 0;
    for(size_t i = 0; i < data.size(); i++) {
        result += data[i] * vec[i];
    }
    return result;
}
// norm (magnitude)
double v_dND::norm() const {
    double sum = 0;
    for(double val : data) {
        sum += val * val;
    }
    return sqrt(sum);
}