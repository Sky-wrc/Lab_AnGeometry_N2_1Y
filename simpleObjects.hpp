#ifndef _SIMPLEOBJECTS_HPP_
#define _SIMPLEOBJECTS_HPP_

template <typename T>
class Matrix;

template <typename T>
struct PointVector {
    T x;
    T y;
    T z;
    T w;
    PointVector(T px, T py, T pz);
    PointVector(T px, T py, T pz, T pw);
    static PointVector<T> fromColumn(const Matrix<T>& column);
};

template <typename T>
struct Vertex {
    PointVector<T> position;
    PointVector<T> normal;
    Vertex();
    Vertex(const PointVector<T>& position, const PointVector<T>& normal);
};

template <typename T>
PointVector<T>::PointVector(T px, T py, T pz) : x(px), y(py), z(pz), w(T(1)) {}

template <typename T>
PointVector<T>::PointVector(T px, T py, T pz, T pw) : x(px), y(py), z(pz), w(pw) {}

template <typename T>
Vertex<T>::Vertex() : position(T(0), T(0), T(0), T(1)), normal(T(0), T(0), T(0), T(0)) {}

template <typename T>
Vertex<T>::Vertex(const PointVector<T>& positionValue, const PointVector<T>& normalValue)
    : position(positionValue), normal(normalValue) {}

template <typename T>
PointVector<T> PointVector<T>::fromColumn(const Matrix<T>& column) {
    if (column.rows() != 4 || column.cols() != 1) {
        std::cout << "expected 4x1 column\n";
        return PointVector<T>(T(0), T(0), T(0), T(0));
    }
    return PointVector<T>(column[0][0], column[1][0], column[2][0], column[3][0]);
}


#endif //_SIMPLEOBJECTS_HPP_