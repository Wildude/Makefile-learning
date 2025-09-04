#include <MatrixfND.hpp>
vflt MatrixfND::getFlatData() const {
    vflt flatData;
    for(const auto& row : data) {
        flatData.insert(flatData.end(), row.getData().begin(), row.getData().end());
    }
    return flatData;
}
//
MatrixfND MatrixfND::convert(const vflt& vec, short vrow , short vcol ){
    if(!vcol)vcol = vec.size();
    if(vrow * vcol != (short)vec.size()){
        throw std::invalid_argument(" vector data is fragmented");
    }
    MatrixfND result(vrow, vcol);
    int size = vec.size();
    for(int i = 0; i < size; i++){ 
        result[i / vcol][i % vcol] = vec[i];
    }
    return result;
}
MatrixfND MatrixfND::convert(const vfND& vec, short vrow , short vcol ){
    return convert(vec.getData(), vrow, vcol);
}
// assignment operators
MatrixfND::MatrixfND(): rows(0), cols(0) {}
const MatrixfND& MatrixfND::operator=(const MatrixfND& other){
    if(this == &other)return *this;
    rows = other.rows;
    cols = other.cols;
    data = other.data;
    return *this;
}
const MatrixfND& MatrixfND::operator=(const vfND& other){
    rows = 1;
    cols = other.size();
    data.clear();
    data.push_back(other);
    return *this;
}
const MatrixfND& MatrixfND::operator=(const vflt& other){
    return operator=(vfND(other));
}
const MatrixfND& MatrixfND::operator=(float other){
    rows = 1;
    cols = 1;
    data.clear();
    data.push_back(other);
    return *this;
}
//
MatrixfND::MatrixfND(float other){
    data.resize(1);
    data[0].resize(1);
    rows = cols = 1;
    data[0][0] = other;
}
MatrixfND::MatrixfND(const MatrixfND& other){
    *this = other;
}
MatrixfND::MatrixfND(short rows_, short cols_) : rows(rows_), cols(cols_) {
    data.resize(rows);
    for(short i = 0; i < rows; i++) {
        data[i].resize(cols_);
    }
}
MatrixfND::MatrixfND(const std::vector<vfND>& data_) : data(data_), rows(data_.size()), cols(data_[0].size()) {
    for(short i = 0; i < rows; i++) {
        if((short)data[i].size() != cols) {
            throw std::invalid_argument("All rows must have the same number of columns");
        }
    }
}
MatrixfND::MatrixfND(const vflt& data_, short drow, short dcol) : rows(drow), cols(dcol) {
    data.resize(rows);
    for(short i = 0; i < rows; i++) {
        data[i].resize(cols);
    }
    setData(data_, drow, dcol);
}
MatrixfND::MatrixfND(const vflt& data_) : MatrixfND(data_, 1, data_.size()){}
// rare func
MatrixfND MatrixfND::addedrow(const vflt& addrow) const {
    MatrixfND result(*this);
    if((short)addrow.size() != cols)
    throw std::invalid_argument(" added vector is unequal to matrix column (" + 
        std::to_string(cols) + " != " + std::to_string(addrow.size()) + ")");
    result.rows++;
    result.data.push_back(addrow);
    return result;
}
MatrixfND MatrixfND::addedcol(const vflt& addcol) const {
    MatrixfND result(*this);
    if((short)addcol.size() != rows)
    throw std::invalid_argument(" added vector is unequal to matrix row (" + 
        std::to_string(rows) + " != " + std::to_string(addcol.size()) + ")");
    result.cols++;
    for(vfND& vrow: result.data)vrow.resize(cols);
    std::cout << "resultcol: \n";
    for(int i = 0; i < rows; i++){
        result[i][cols - 1] = addcol[i];
        std::cout << result[i][cols - 1] << std::endl;
    }
    return result;
}
MatrixfND MatrixfND::subMatrix(short row, short col) const {
    if(row > rows || col > cols) {
        throw std::out_of_range("Index out of range");
    }
    row = row <= 0 ? rows : row;
    col = col <= 0 ? cols : col;
    MatrixfND result(row, col);
    for(short i = 0; i < row; i++) {
        for(short j = 0 ; j < col; j++) {
            result[i][j] = data[i][j];
        }
    }
    return result;
}
// returns the submatrix starting from row "index" to "index" + vector count
MatrixfND MatrixfND::subMatrix_Ri(int index, int count ){
    if(count < 0){
        throw std::invalid_argument("Submatrix count can't be negative");
    }
    if(index < 0 || index + count > rows){
        throw std::out_of_range("Index out of range");
    }
    count = count ? count : rows - index;
    MatrixfND result;
    for(int i = 0; i < count; i++){
        result.addrow(data[index + i].getData());
    }
    return result;
}
//
const MatrixfND& MatrixfND::addrow(const vflt& nrow){
    if(cols){
        if((short)nrow.size() != cols)throw std::invalid_argument(" vector to add is unequal to matrix column");
    }
    else cols = nrow.size();
    rows++;
    data.push_back(nrow);
    return *this;
}
const MatrixfND& MatrixfND::addcol(const vflt& ncol){
    if((short)ncol.size() != rows)throw std::invalid_argument(" vector to add is unequal to matrix row");
    cols++;
    for(vfND& vrow: data)vrow.resize(cols);
    for(int i = 0; i < rows; i++)
    data[i][cols - 1] = ncol[i];
    return *this;
}
// appends a matrix on this matrix 
// (works only if they have the same columns)
// (!!! throws exception otherwise !!!)
const MatrixfND& MatrixfND::appendMat(const MatrixfND& other){
    if(cols){
        if(other.cols != cols){
            throw std::invalid_argument(" Cols of the appended matrix are not equal");
        }
    }
    else cols = other.cols;
    for(const vfND& rowi : other.data){
        addrow(rowi.getData());
    }
    return *this;
}
//
void MatrixfND::setCol(int index, const vflt& vec){
    if(rows < (short)vec.size()){
        throw std::invalid_argument(" the vector is larger than the matrix rows");
    }
    for(size_t i = 0; i < vec.size(); i++){
        data[i][index] = vec[i];
    }
}
void MatrixfND::setCol(int index, const vfND& vec){
    setCol(index, vec.getData());
}
//
vfND& MatrixfND::operator[](short row) {
    if(row < 0 || row >= rows) {
        throw std::out_of_range("Index out of range");
    }
    return data[row];
}
const vfND& MatrixfND::operator[](short row) const {
    if(row < 0 || row >= rows) {
        throw std::out_of_range("Index out of range");
    }
    return data[row];
}
vfND MatrixfND::operator()(short col) const {
    if(col < 0 || col > cols){
        throw std::out_of_range("Index out of range");
    }
    vfND result(rows);
    for(int i = 0; i < rows; i++)result[i] = data[i][col];
    return result;
}
vfND MatrixfND::lastCol() const{
    vfND result(rows);
    for(int i = 0; i < rows; i++) result[i] = data[i][cols - 1];
    return result;
}
//
std::vector<vfND>& MatrixfND::getData() {
    return data;
}
const std::vector<vfND>& MatrixfND::getData() const {
    return data;
}
short MatrixfND::getRows() const {
    return rows;
}
short MatrixfND::getCols() const {
    return cols;
}
void MatrixfND::setData(const vflt& vecdata, short vrow, short vcol){
    data.resize(vrow);
    rows = vrow; cols = vcol;
    int size = vecdata.size();
    for(int i = 0; i < size; i++){
        data[i / cols][i % cols] = vecdata[i];
    }
}
void MatrixfND::setData(const std::vector<vfND>& newData) {
    data = newData;
    rows = newData.size();
    cols = newData[0].size();
}
void MatrixfND::setData(const MatrixfND& newMat){
    setData(newMat.data);
}
MatrixfND MatrixfND::operator+(const MatrixfND& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] + other[i][j];
        }
    }
    return result;
}
MatrixfND MatrixfND::operator-(const MatrixfND& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
    }
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] - other[i][j];
        }
    }
    return result;
}
MatrixfND MatrixfND::operator*(float scalar) const {
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] * scalar;
        }
    }
    return result;
}
MatrixfND MatrixfND::operator/(float scalar) const {
    if(scalar == 0) {
        throw std::invalid_argument("Division by zero");
    }
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] / scalar;
        }
    }
    return result;
}
MatrixfND MatrixfND::operator*(const MatrixfND& other) const {
    if(cols != other.rows) {
        throw std::invalid_argument("Matrix multiplication requires compatible dimensions");
    }
    MatrixfND result(rows, other.cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < other.cols; j++) {
            float sum = 0;
            for(short k = 0; k < cols; k++) {
                sum += data[i][k] * other[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}
MatrixfND MatrixfND::transpose() const {
    MatrixfND result(cols, rows);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[j][i] = data[i][j];
        }
    }
    return result;
}
const MatrixfND& MatrixfND::makeTranspose(){
    *this = this->transpose();
    return *this;
}
const MatrixfND& MatrixfND::operator+=(const MatrixfND& other) {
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
const MatrixfND& MatrixfND::operator-=(const MatrixfND& other) {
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
const MatrixfND& MatrixfND::operator*=(float scalar) {
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            data[i][j] *= scalar;
        }
    }
    return *this;
}
const MatrixfND& MatrixfND::operator/=(float scalar) {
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
const MatrixfND& MatrixfND::operator*=(const MatrixfND& other) {
    if(cols != other.rows) {
        throw std::invalid_argument("Matrix multiplication requires compatible dimensions");
    }
    MatrixfND result(rows, other.cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < other.cols; j++) {
            float sum = 0;
            for(short k = 0; k < cols; k++) {
                sum += data[i][k] * other[k][j];
            }
            result[i][j] = sum;
        }
    }
    *this = result;
    return *this;
}
bool MatrixfND::operator==(const MatrixfND& other) const {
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
bool MatrixfND::operator!=(const MatrixfND& other) const {
    return !(*this == other);
}
vfND MatrixfND::operator*(const vfND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for multiplication");
    }
    vfND result(vec.size());
    for(short i = 0; i < rows; i++) {
        float sum = 0;
        for(short j = 0; j < cols; j++) {
            sum += data[i][j] * vec[j];
        }
        result[i] = sum;
    }
    return result;
}
MatrixfND MatrixfND::inverseGauss() const {
    if(cols != rows){
        throw std::invalid_argument("Matrix must be square for inversion");
    }
    // Implementing a simple Gauss-Jordan elimination for matrix inversion
    MatrixfND augmented(rows, 2 * cols);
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
        float pivot = augmented[i][i];
        if(pivot == 0) {
            throw std::invalid_argument("Matrix is singular and cannot be inverted");
        }
        for(short j = 0; j < 2 * cols; j++) {
            augmented[i][j] /= pivot;
        }
        // Eliminate other rows
        for(short k = 0; k < rows; k++) {
            if(k != i) {
                float factor = augmented[k][i];
                for(short j = 0; j < 2 * cols; j++) {
                    augmented[k][j] -= factor * augmented[i][j];
                }
            }
        }
    }
    MatrixfND inverse(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            inverse[i][j] = augmented[i][j + cols];
        }
    }
    return inverse;
}
MatrixfND MatrixfND::inverse() const {
    return inverseCofactor();
}
MatrixfND MatrixfND::operator+(const vfND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for addition");
    }
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] + vec[j];
        }
    }
    return result;
}
MatrixfND MatrixfND::operator-(const vfND& vec) const {
    if(cols != vec.size()) {
        throw std::invalid_argument("Matrix and vector dimensions do not match for subtraction");
    }
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = data[i][j] - vec[j];
        }
    }
    return result;
}
MatrixfND MatrixfND::minor(short row, short col) const {
    if(row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Index out of range for minor");
    }
    MatrixfND result(rows - 1, cols - 1);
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
float MatrixfND::determinant() const {
    if(rows != cols) {
        throw std::invalid_argument("Determinant is only defined for square matrices");
    }
    if(rows == 1) {
        return data[0][0];
    }
    if(rows == 2) {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }
    float det = 0;
    for(short j = 0; j < cols; j++) {
        det += (j % 2 == 0 ? 1 : -1) * data[0][j] * minor(0, j).determinant();
    }
    return det;
}
float MatrixfND::cofactor(short ix, short jx) const{
    if(ix < 0 || ix > rows || jx < 0 || jx > cols){
        throw std::invalid_argument(" cofactor entry out of bounds");
    }
    return ((ix + jx) % 2 ? -1 : 1) * minor(ix, jx).determinant();
}
MatrixfND MatrixfND::cofactor() const{
    MatrixfND result(rows, cols);
    for(short i = 0; i < rows; i++) {
        for(short j = 0; j < cols; j++) {
            result[i][j] = cofactor(i, j);
        }
    }
    return result;
}
MatrixfND MatrixfND::adjugate() const {
    return cofactor().transpose();
}
MatrixfND MatrixfND::inverseCofactor() const {
    float det = determinant();
    if(det == 0) {
        throw std::invalid_argument("Matrix is singular and cannot be inverted");
    }
    return adjugate() / det;
}

std::ostream& operator<<(std::ostream& os, const MatrixfND& mat) {
    for(short i = 0; i < mat.rows; i++) {
        for(short j = 0; j < mat.cols; j++) {
            os << mat.data[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}
std::ifstream& operator>>(std::ifstream& is, MatrixfND& mat) {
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
