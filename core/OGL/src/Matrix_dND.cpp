#include <Matrix_dND.hpp>
std::vector<double> Matrix_dND::getFlatData() const {
    std::vector<double> flatData;
    for(const auto& row : data) {
        flatData.insert(flatData.end(), row.getData().begin(), row.getData().end());
    }
    return flatData;
}
//
Matrix_dND Matrix_dND::convert(const std::vector<double>& vec, short vrow , short vcol ){
    if(!vcol)vcol = vec.size();
    if(vrow * vcol != (short)vec.size()){
        throw std::invalid_argument(" vector data is fragmented");
    }
    Matrix_dND result(vrow, vcol);
    int size = vec.size();
    for(int i = 0; i < size; i++){ 
        result[i / vcol][i % vcol] = vec[i];
    }
    return result;
}
Matrix_dND Matrix_dND::convert(const v_dND& vec, short vrow , short vcol ){
    return convert(vec.getData(), vrow, vcol);
}
//
Matrix_dND::Matrix_dND(short rows_, short cols_) : rows(rows_), cols(cols_) {
    data.resize(rows);
    for(short i = 0; i < rows; i++) {
        data[i].resize(cols_);
    }
}
Matrix_dND::Matrix_dND(const std::vector<v_dND>& data_) : data(data_), rows(data_.size()), cols(data_[0].size()) {
    for(short i = 0; i < rows; i++) {
        if(data[i].size() != cols) {
            throw std::invalid_argument("All rows must have the same number of columns");
        }
    }
}
Matrix_dND::Matrix_dND(const std::vector<double> data_, short drow, short dcol) : rows(drow), cols(dcol) {
    data.resize(rows);
    for(short i = 0; i < rows; i++) {
        data[i].resize(cols);
    }
    setData(data_, drow, dcol);
}
v_dND& Matrix_dND::operator[](short row) {
    if(row < 0 || row >= rows) {
        throw std::out_of_range("Index out of range");
    }
    return data[row];
}
const v_dND& Matrix_dND::operator[](short row) const {
    if(row < 0 || row >= rows) {
        throw std::out_of_range("Index out of range");
    }
    return data[row];
}
std::vector<v_dND>& Matrix_dND::getData() {
    return data;
}
const std::vector<v_dND>& Matrix_dND::getData() const {
    return data;
}
short Matrix_dND::getRows() const {
    return rows;
}
short Matrix_dND::getCols() const {
    return cols;
}
void Matrix_dND::setData(const std::vector<double>& vecdata, short vrow, short vcol){
    data.resize(vrow);
    rows = vrow; cols = vcol;
    int size = vecdata.size();
    for(int i = 0; i < size; i++){
        data[i / cols][i % cols] = vecdata[i];
    }
}
void Matrix_dND::setData(const std::vector<v_dND>& newData) {
    data.clear();
    data = newData;
}
void Matrix_dND::setData(const Matrix_dND& newMat){
    setData(newMat.data);
}
Matrix_dND Matrix_dND::operator+(const Matrix_dND& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] + other[i][j];
        }
    }
    return result;
}
Matrix_dND Matrix_dND::operator-(const Matrix_dND& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
    }
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] - other[i][j];
        }
    }
    return result;
}
Matrix_dND Matrix_dND::operator*(double scalar) const {
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] * scalar;
        }
    }
    return result;
}
Matrix_dND Matrix_dND::operator/(double scalar) const {
    if(scalar == 0) {
        throw std::invalid_argument("Division by zero");
    }
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] / scalar;
        }
    }
    return result;
}
Matrix_dND Matrix_dND::operator*(const Matrix_dND& other) const {
    if(cols != other.rows) {
        throw std::invalid_argument("Matrix multiplication requires compatible dimensions");
    }
    Matrix_dND result(rows, other.cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < other.cols; j++) {
            double sum = 0;
            for(short k = 0; k < cols; k++) {
                sum += data[i][k] * other[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}
Matrix_dND Matrix_dND::transpose() const {
    Matrix_dND result(cols, rows);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[j][i] = data[i][j];
        }
    }
    return result;
}
const Matrix_dND& Matrix_dND::makeTranspose(){
    *this = this->transpose();
    return *this;
}
const Matrix_dND& Matrix_dND::operator+=(const Matrix_dND& other) {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            data[i][j] += other[i][j];
        }
    }
    return *this;
}
const Matrix_dND& Matrix_dND::operator-=(const Matrix_dND& other) {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
    }
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            data[i][j] -= other[i][j];
        }
    }
    return *this;
}
const Matrix_dND& Matrix_dND::operator*=(double scalar) {
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            data[i][j] *= scalar;
        }
    }
    return *this;
}
const Matrix_dND& Matrix_dND::operator/=(double scalar) {
    if(scalar == 0) {
        throw std::invalid_argument("Division by zero");
    }
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            data[i][j] /= scalar;
        }
    }
    return *this;
}
const Matrix_dND& Matrix_dND::operator*=(const Matrix_dND& other) {
    if(cols != other.rows) {
        throw std::invalid_argument("Matrix multiplication requires compatible dimensions");
    }
    Matrix_dND result(rows, other.cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < other.cols; j++) {
            double sum = 0;
            for(short k = 0; k < cols; k++) {
                sum += data[i][k] * other[k][j];
            }
            result[i][j] = sum;
        }
    }
    *this = result;
    return *this;
}
bool Matrix_dND::operator==(const Matrix_dND& other) const {
    if(rows != other.rows || cols != other.cols) {
        return false;
    }
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            if(data[i][j] != other[i][j]) {
                return false;
            }
        }
    }
    return true;
}
bool Matrix_dND::operator!=(const Matrix_dND& other) const {
    return !(*this == other);
}
v_dND Matrix_dND::operator*(const v_dND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for multiplication");
    }
    v_dND result(vec.size());
    for(short i = 0; i < rows; i++) {
        double sum = 0;
        for(short j = 0; j < cols; j++) {
            sum += data[i][j] * vec[j];
        }
        result[i] = sum;
    }
    return result;
}
Matrix_dND Matrix_dND::inverseGauss() const {
    if(cols != rows){
        throw std::invalid_argument("Matrix must be square for inversion");
    }
    // Implementing a simple Gauss-Jordan elimination for matrix inversion
    Matrix_dND augmented(rows, 2 * cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            augmented[i][j] = data[i][j];
            if(i == j) {
                augmented[i][j + cols] = 1.0f; // Identity matrix
            } else {
                augmented[i][j + cols] = 0.0f;
            }
        }
    }
    for(short i = 0; i < rows; i++) {
        // Find pivot
        double pivot = augmented[i][i];
        if(pivot == 0) {
            throw std::invalid_argument("Matrix is singular and cannot be inverted");
        }
        for(short j = 0; j < 2 * cols; j++) {
            augmented[i][j] /= pivot;
        }
        // Eliminate other rows
        for(short k = 0; k < rows; k++) {
            if(k != i) {
                double factor = augmented[k][i];
                for(short j = 0; j < 2 * cols; j++) {
                    augmented[k][j] -= factor * augmented[i][j];
                }
            }
        }
    }
    Matrix_dND inverse(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            inverse[i][j] = augmented[i][j + cols];
        }
    }
    return inverse;
}
Matrix_dND Matrix_dND::inverse() const {
    return inverseCofactor();
}
Matrix_dND Matrix_dND::operator+(const v_dND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for addition");
    }
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] + vec[j];
        }
    }
    return result;
}
Matrix_dND Matrix_dND::operator-(const v_dND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for subtraction");
    }
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] - vec[j];
        }
    }
    return result;
}
Matrix_dND Matrix_dND::minor(short row, short col) const {
    if(row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Index out of range for minor");
    }
    Matrix_dND result(rows - 1, cols - 1);
    for(short i = 0, r = 0; i < rows; i++) {
        if(i == row) continue;
        for(short j = 0, c = 0; j < cols; j++) {
            if(j == col) continue;
            result[r][c] = data[i][j];
            c++;
        }
        r++;
    }
    return result;
}
double Matrix_dND::determinant() const {
    if(rows != cols) {
        throw std::invalid_argument("Determinant is only defined for square matrices");
    }
    if(rows == 1) {
        return data[0][0];
    }
    if(rows == 2) {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }
    double det = 0;
    for(short j = 0; j < cols; j++) {
        det += (j % 2 == 0 ? 1 : -1) * data[0][j] * minor(0, j).determinant();
    }
    return det;
}
double Matrix_dND::cofactor(short ix, short jx) const{
    if(ix < 0 || ix > rows || jx < 0 || jx > cols){
        throw std::invalid_argument(" cofactor entry out of bounds");
    }
    return ((ix + jx) % 2 ? -1 : 1) * minor(ix, jx).determinant();
}
Matrix_dND Matrix_dND::cofactor() const{
    Matrix_dND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = cofactor(i, j);
        }
    }
    return result;
}
Matrix_dND Matrix_dND::adjugate() const {
    return cofactor().transpose();
}
Matrix_dND Matrix_dND::inverseCofactor() const {
    double det = determinant();
    if(det == 0) {
        throw std::invalid_argument("Matrix is singular and cannot be inverted");
    }
    return adjugate() / det;
}
std::ostream& operator<<(std::ostream& os, const Matrix_dND& mat) {
    for(short i = 0; i < mat.rows; i++) {
        for(short j = 0; j < mat.cols; j++) {
            os << mat.data[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}
std::ifstream& operator>>(std::ifstream& is, Matrix_dND& mat) {
    std::cout << " matrix entry: \n";
    std::cout << " size = " << mat.rows << "x" << mat.cols << std::endl;
    for(short i = 0; i < mat.rows; i++) {
        for(short j = 0; j < mat.cols; j++) {
            std::cout << " entry(" << i << ", " << j << "): ";
            is >> mat.data[i][j];
        }
    }
    return is;
}
