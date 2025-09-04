// Matrix for float/double classes
#pragma once
#include <vectorfND.hpp>
class MatrixfND {
    std::vector<vfND> data;
    short rows, cols;
    public:
    //
    vflt getFlatData() const;
    //
    static MatrixfND convert(const vflt& vec, short vrow = 1, short vcol = 0);
    static /*inline*/ MatrixfND convert(const vfND& vec, short vrow = 1, short vcol = 0);
    // assignment operators
    MatrixfND();
    const MatrixfND& operator=(const MatrixfND& other);
    const MatrixfND& operator=(const vfND& other);
    const MatrixfND& operator=(const vflt& other);
    const MatrixfND& operator=(float other);
    //
    MatrixfND(float other);
    MatrixfND(const MatrixfND& other);
    MatrixfND(short rows_, short cols_);
    MatrixfND(const std::vector<vfND>& data_);
    MatrixfND(const vflt& data_, short drow, short dcol);
    MatrixfND(const vflt& data_);
    // rare func
    MatrixfND addedrow(const vflt& addrow) const;
    MatrixfND addedcol(const vflt& addcol) const;
    MatrixfND subMatrix(short row, short col) const;
    // returns the submatrix starting from row "index" to "index" + vector count
    MatrixfND subMatrix_Ri(int index, int count = 0);
    //
    const MatrixfND& addrow(const vflt& nrow);
    const MatrixfND& addcol(const vflt& ncol);
    // appends a matrix on this matrix 
    // (works only if they have the same columns)
    // (!!! throws exception otherwise !!!)
    const MatrixfND& appendMat(const MatrixfND& other);
    //
    void setCol(int index, const vflt& vec);
    /*inline*/ void setCol(int index, const vfND& vec);
    //
    vfND& operator[](short row);
    const vfND& operator[](short row) const;
    vfND operator()(short col) const;
    vfND lastCol() const;
    //
    std::vector<vfND>& getData();
    const std::vector<vfND>& getData() const;
    short getRows() const;
    short getCols() const;
    void setData(const vflt& vecdata, short vrow, short vcol);
    void setData(const std::vector<vfND>& newData);
    void setData(const MatrixfND& newMat);
    MatrixfND operator+(const MatrixfND& other) const;
    MatrixfND operator-(const MatrixfND& other) const;
    MatrixfND operator*(float scalar) const;
    MatrixfND operator/(float scalar) const;
    MatrixfND operator*(const MatrixfND& other) const;
    MatrixfND transpose() const;
    const MatrixfND& makeTranspose();
    const MatrixfND& operator+=(const MatrixfND& other);
    const MatrixfND& operator-=(const MatrixfND& other);
    const MatrixfND& operator*=(float scalar);
    const MatrixfND& operator/=(float scalar);
    const MatrixfND& operator*=(const MatrixfND& other);
    bool operator==(const MatrixfND& other) const;
    bool operator!=(const MatrixfND& other) const;
    vfND operator*(const vfND& vec) const;
    MatrixfND inverseGauss() const;
    MatrixfND inverse() const;
    MatrixfND operator+(const vfND& vec) const;
    MatrixfND operator-(const vfND& vec) const;
    MatrixfND minor(short row, short col) const;
    float determinant() const;
    float cofactor(short ix, short jx) const;
    MatrixfND cofactor() const;
    MatrixfND adjugate() const;
    MatrixfND inverseCofactor() const;
    friend std::ostream& operator<<(std::ostream&, const MatrixfND&);
    friend std::ifstream& operator>>(std::ifstream&, MatrixfND&);
};
