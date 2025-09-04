#pragma once
#include <vector_dND.hpp>
class Matrix_dND {
    std::vector<v_dND> data;
    short rows, cols;
    public:
    //
    std::vector<double> getFlatData() const;
    //
    static Matrix_dND convert(const std::vector<double>& vec, short vrow = 1, short vcol = 0);
    static /*inline*/ Matrix_dND convert(const v_dND& vec, short vrow = 1, short vcol = 0);
    //
    Matrix_dND(short rows_, short cols_);
    Matrix_dND(const std::vector<v_dND>& data_);
    Matrix_dND(const std::vector<double> data_, short drow, short dcol);
    v_dND& operator[](short row);    
    const v_dND& operator[](short row) const;
    std::vector<v_dND>& getData();
    const std::vector<v_dND>& getData() const;
    short getRows() const;
    short getCols() const;
    void setData(const std::vector<double>& vecdata, short vrow, short vcol);
    void setData(const std::vector<v_dND>& newData);
    void setData(const Matrix_dND& newMat);
    Matrix_dND operator+(const Matrix_dND& other) const;
    Matrix_dND operator-(const Matrix_dND& other) const;
    Matrix_dND operator*(double scalar) const;
    Matrix_dND operator/(double scalar) const;
    Matrix_dND operator*(const Matrix_dND& other) const;
    Matrix_dND transpose() const;
    const Matrix_dND& makeTranspose();
    const Matrix_dND& operator+=(const Matrix_dND& other);
    const Matrix_dND& operator-=(const Matrix_dND& other);
    const Matrix_dND& operator*=(double scalar);
    const Matrix_dND& operator/=(double scalar);
    const Matrix_dND& operator*=(const Matrix_dND& other);
    bool operator==(const Matrix_dND& other) const;
    bool operator!=(const Matrix_dND& other) const;
    v_dND operator*(const v_dND& vec) const;
    Matrix_dND inverseGauss() const;
        
    Matrix_dND inverse() const;
    Matrix_dND operator+(const v_dND& vec) const;
    Matrix_dND operator-(const v_dND& vec) const;
    Matrix_dND minor(short row, short col) const;
    double determinant() const;
    double cofactor(short ix, short jx) const;
    Matrix_dND cofactor() const;
    Matrix_dND adjugate() const;
    Matrix_dND inverseCofactor() const;
    friend std::ostream& operator<<(std::ostream&, const Matrix_dND&);
    friend std::ifstream& operator>>(std::ifstream&, Matrix_dND&);
};
