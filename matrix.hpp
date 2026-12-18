#ifndef _MATRIX_HPP_
#define _MATRIX_HPP_

#include <iostream>
#include <cstddef>
#include <cmath>
#include "simpleObjects.hpp"

template <typename T>
T absoluteValue(T value) {
    if (value < T(0))
        return -value;
    return value;
}

template <typename T>
class Matrix {
private:
    T** data;
    size_t rowCount;
    size_t colCount;
    void destroy();
public:
    Matrix(size_t rows, size_t cols);
    Matrix(const Matrix<T>& other);
    Matrix<T>& operator=(const Matrix<T>& other);
    ~Matrix();

    static Matrix<T> pointV4(T x, T y, T z);
    static Matrix<T> fromPointVector(const PointVector<T>& value);
    static Matrix<T> directionV4(T x, T y, T z);
    static Matrix<T> createEMatrix(size_t n);
    static Matrix<T> translation4(T x, T y, T z);
    static Matrix<T> scale4(T sx, T sy, T sz);
    static Matrix<T> rotationX4(T radians);
    static Matrix<T> rotationY4(T radians);
    static Matrix<T> rotationZ4(T radians);
    static Matrix<T> perspective4(T fovYRadians, T aspect, T nearPlane, T farPlane);

    size_t rows() const;
    size_t cols() const;
    T* operator[](size_t x);
    const T* operator[](size_t x) const;
    Matrix<T> operator+(const Matrix<T>& other) const;
    Matrix<T> operator-(const Matrix<T>& other) const;
    Matrix<T> operator*(T scalar) const;
    Matrix<T> operator*(const Matrix<T>& other) const;
    Matrix<T> transposed() const;
    Matrix<T> inverse() const;
    Matrix<T> normalTransform4() const;
};

template <typename T>
void Matrix<T>::destroy() {
    if (data != nullptr) {
        for (size_t i = 0; i < rowCount; i++)
            delete[] data[i];
        delete[] data;
        data = nullptr;
    }
    rowCount = 0;
    colCount = 0;
}

template <typename T>
Matrix<T>::Matrix(size_t rows, size_t cols) : data(nullptr), rowCount(rows), colCount(cols) {
    if (rowCount == 0)
        return;
    data = new T*[rowCount];
    for (size_t i = 0; i < rowCount; i++) {
        data[i] = new T[colCount];
        for (size_t j = 0; j < colCount; j++)
            data[i][j] = T();
    }
}
//
template <typename T>
Matrix<T>::Matrix(const Matrix<T>& other) : data(nullptr), rowCount(0), colCount(0) {
    *this = other;
}

template <typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix<T>& other) {
    if (this == &other)
        return *this;
    T** copy = nullptr;
    if (other.rowCount > 0) {
        copy = new T*[other.rowCount];
        for (size_t i = 0; i < other.rowCount; i++) {
            copy[i] = new T[other.colCount];
            for (size_t j = 0; j < other.colCount; j++)
                copy[i][j] = other.data[i][j];
        }
    }
    destroy();
    data = copy;
    rowCount = other.rowCount;
    colCount = other.colCount;
    return *this;
}

template <typename T>
Matrix<T>::~Matrix() {
    destroy();
}

template <typename T>
Matrix<T> Matrix<T>::pointV4(T x, T y, T z) {
    Matrix<T> result(4, 1);
    result.data[0][0] = x;
    result.data[1][0] = y;
    result.data[2][0] = z;
    result.data[3][0] = T(1);
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::fromPointVector(const PointVector<T>& value) {
    Matrix<T> result(4, 1);
    result.data[0][0] = value.x;
    result.data[1][0] = value.y;
    result.data[2][0] = value.z;
    result.data[3][0] = value.w;
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::directionV4(T x, T y, T z) {
    Matrix<T> result(4, 1);
    result.data[0][0] = x;
    result.data[1][0] = y;
    result.data[2][0] = z;
    result.data[3][0] = T(0);
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::createEMatrix(size_t n) {
    Matrix<T> result(n, n);
    for (size_t i = 0; i < n; i++)
        result.data[i][i] = T(1);
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::translation4(T x, T y, T z) {
    Matrix<T> result = createEMatrix(4);
    result.data[0][3] = x;
    result.data[1][3] = y;
    result.data[2][3] = z;
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::scale4(T sx, T sy, T sz) {
    Matrix<T> result = createEMatrix(4);
    result.data[0][0] = sx;
    result.data[1][1] = sy;
    result.data[2][2] = sz;
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::rotationX4(T radians) {
    T c = std::cos(radians);
    T s = std::sin(radians);
    Matrix<T> result = createEMatrix(4);
    result.data[1][1] = c;
    result.data[1][2] = -s;
    result.data[2][1] = s;
    result.data[2][2] = c;
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::rotationY4(T radians) {
    T c = std::cos(radians);
    T s = std::sin(radians);
    Matrix<T> result = createEMatrix(4);
    result.data[0][0] = c;
    result.data[0][2] = s;
    result.data[2][0] = -s;
    result.data[2][2] = c;
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::rotationZ4(T radians) {
    T c = std::cos(radians);
    T s = std::sin(radians);
    Matrix<T> result = createEMatrix(4);
    result.data[0][0] = c;
    result.data[0][1] = -s;
    result.data[1][0] = s;
    result.data[1][1] = c;
    return result;
}
//
template <typename T>
Matrix<T> Matrix<T>::perspective4(T fovYRadians, T aspect, T nearPlane, T farPlane) {
    if (fovYRadians == T(0) || aspect == T(0) || nearPlane == T(0) || nearPlane == farPlane) {
        std::cout << "invalid perspective\n";
        return Matrix<T>(4, 4);
    }
    T tga = T(1) / std::tan(fovYRadians / T(2));
    Matrix<T> result(4, 4);
    result.data[0][0] = tga / aspect;
    result.data[1][1] = tga;
    result.data[2][2] = (farPlane + nearPlane) / (nearPlane - farPlane);
    result.data[2][3] = (T(2) * farPlane * nearPlane) / (nearPlane - farPlane);
    result.data[3][2] = -T(1);
    return result;
}

template <typename T>
size_t Matrix<T>::rows() const {
    return rowCount;
}

template <typename T>
size_t Matrix<T>::cols() const {
    return colCount;
}

template <typename T>
T* Matrix<T>::operator[](size_t x) {
    static T missing = T();
    if (data == nullptr || x >= rowCount) {
        std::cout << "row index out of range\n";
        return &missing;
    }
    return data[x];
}

template <typename T>
const T* Matrix<T>::operator[](size_t x) const {
    static T missing = T();
    if (data == nullptr || x >= rowCount) {
        std::cout << "row index out of range\n";
        return &missing;
    }
    return data[x];
}

template <typename T>
Matrix<T> Matrix<T>::operator+(const Matrix<T>& other) const {
    if (rowCount != other.rowCount || colCount != other.colCount) {
        std::cout << "matrix sizes do not match\n";
        return Matrix<T>(0, 0);
    }
    Matrix<T> result(rowCount, colCount);
    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < colCount; j++)
            result.data[i][j] = data[i][j] + other.data[i][j];
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator-(const Matrix<T>& other) const {
    if (rowCount != other.rowCount || colCount != other.colCount) {
        std::cout << "matrix sizes do not match\n";
        return Matrix<T>(0, 0);
    }
    Matrix<T> result(rowCount, colCount);
    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < colCount; j++)
            result.data[i][j] = data[i][j] - other.data[i][j];
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator*(T scalar) const {
    Matrix<T> result(rowCount, colCount);
    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < colCount; j++)
            result.data[i][j] = data[i][j] * scalar;
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
    if (colCount != other.rowCount) {
        std::cout << "matrix sizes do not match\n";
        return Matrix<T>(0, 0);
    }
    Matrix<T> result(rowCount, other.colCount);
    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < other.colCount; j++) {
            T sum = T();
            for (size_t k = 0; k < colCount; k++)
                sum += data[i][k] * other.data[k][j];
            result.data[i][j] = sum;
        }
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::transposed() const {
    Matrix<T> result(colCount, rowCount);
    for (size_t i = 0; i < rowCount; i++) {
        for (size_t j = 0; j < colCount; j++)
            result.data[j][i] = data[i][j];
    }
    return result;
}
//Гаусс-Жордан:
template <typename T>
Matrix<T> Matrix<T>::inverse() const {
    if (rowCount != colCount || rowCount == 0) {
        std::cout << "inverse needs a non-empty square matrix\n";
        return Matrix<T>(0, 0);
    }
    size_t n = rowCount;
    Matrix<T> aug(n, n * 2);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++)
            aug.data[i][j] = data[i][j];
        aug.data[i][i + n] = T(1);
    }
    for (size_t col = 0; col < n; col++) {
        size_t pivot = col;
        T best = absoluteValue(aug.data[col][col]);
        for (size_t row = col + 1; row < n; row++) {
            T value = absoluteValue(aug.data[row][col]);
            if (value > best) {
                best = value;
                pivot = row;
            }
        }
        if (best == T(0)) {
            std::cout << "matrix is singular(determinant is 0)\n";
            return Matrix<T>(0, 0);
        }
        if (pivot != col) {
            for (size_t j = 0; j < n * 2; j++) {
                T tmp = aug.data[pivot][j];
                aug.data[pivot][j] = aug.data[col][j];
                aug.data[col][j] = tmp;
            }
        }
        T divisor = aug.data[col][col];
        for (size_t j = 0; j < n * 2; j++)
            aug.data[col][j] /= divisor;
        for (size_t row = 0; row < n; row++) {
            if (row == col)
                continue;
            T factor = aug.data[row][col];
            for (size_t j = 0; j < n * 2; j++)
                aug.data[row][j] -= factor * aug.data[col][j];
        }
    }
    Matrix<T> result(n, n);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++)
            result.data[i][j] = aug.data[i][j + n];
    }
    return result;
}

template <typename T>
Matrix<T> Matrix<T>::normalTransform4() const {
    if (rowCount < 3 || colCount < 3) {
        std::cout << "normal transform needs at least 3x3\n";
        return Matrix<T>(4, 4);
    }
    Matrix<T> linear(3, 3);
    for (size_t i = 0; i < 3; i++) {
        for (size_t j = 0; j < 3; j++)
            linear.data[i][j] = data[i][j];
    }
    Matrix<T> invTranspose = linear.inverse().transposed();
    if (invTranspose.rowCount != 3)
        return Matrix<T>(4, 4);
    Matrix<T> result(4, 4);
    for (size_t i = 0; i < 3; i++) {
        for (size_t j = 0; j < 3; j++)
            result.data[i][j] = invTranspose.data[i][j];
    }
    result.data[3][3] = T(1);
    return result;
}

template <typename T>
int isColumnV4(const Matrix<T>& m) {
    if (m.rows() == 4 && m.cols() == 1)
        return 1;
    std::cout << "expected 4x1 column\n";
    return 0;
}

template <typename T>
T scalarProductV4(const Matrix<T>& a, const Matrix<T>& b) {
    if (!isColumnV4(a) || !isColumnV4(b))
        return T();
    return a[0][0] * b[0][0] + a[1][0] * b[1][0] + a[2][0] * b[2][0];
}

template <typename T>
Matrix<T> crossProductV4(const Matrix<T>& a, const Matrix<T>& b) {
    if (!isColumnV4(a) || !isColumnV4(b))
        return Matrix<T>::directionV4(T(0), T(0), T(0));
    return Matrix<T>::directionV4(
        a[1][0] * b[2][0] - a[2][0] * b[1][0],
        a[2][0] * b[0][0] - a[0][0] * b[2][0],
        a[0][0] * b[1][0] - a[1][0] * b[0][0]);
}

template <typename T>
T lengthVectorV4(const Matrix<T>& v) {
    if (!isColumnV4(v))
        return T();
    return std::sqrt(scalarProductV4(v, v));
}

template <typename T>
Matrix<T> normalizedVectorV4(const Matrix<T>& v) {
    T len = lengthVectorV4(v);
    if (len == T(0)) {
        std::cout << "zero length\n";
        return Matrix<T>::directionV4(T(0), T(0), T(0));
    }
    return Matrix<T>::directionV4(v[0][0] / len, v[1][0] / len, v[2][0] / len);
}

template <typename T>
Matrix<T> perspectiveDivideV4(const Matrix<T>& p) {
    if (!isColumnV4(p))
        return Matrix<T>::pointV4(T(0), T(0), T(0));
    if (p[3][0] == T(0)) {
        std::cout << "w is zero\n";
        return Matrix<T>::pointV4(T(0), T(0), T(0));
    }
    return Matrix<T>::pointV4(p[0][0] / p[3][0], p[1][0] / p[3][0], p[2][0] / p[3][0]);
}

#endif //_MATRIX_HPP_