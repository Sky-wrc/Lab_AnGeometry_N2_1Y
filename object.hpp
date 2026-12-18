#ifndef _OBJECT_HPP_
#define _OBJECT_HPP_

#include "mesh.hpp"

template <typename T>
class Object {
private:
    Mesh<T> localMesh;
    Matrix<T> model;
    T positionX;
    T positionY;
    T positionZ;
    T rotationX;
    T rotationY;
    T rotationZ;
    T scaleX;
    T scaleY;
    T scaleZ;
    void updateModel();
public:
    Object();

    Mesh<T>& mesh();
    const Matrix<T>& modelMatrix() const;
    void setPosition(T x, T y, T z);
    void position(T& x, T& y, T& z) const;
    void setRotation(T xRadians, T yRadians, T zRadians);
    void rotation(T& xRadians, T& yRadians, T& zRadians) const;
    void setScale(T sx, T sy, T sz);
    void scale(T& sx, T& sy, T& sz) const;
};

template <typename T>
Object<T>::Object()
    : localMesh(),
      model(Matrix<T>::createEMatrix(4)),
      positionX(T(0)),
      positionY(T(0)),
      positionZ(T(0)),
      rotationX(T(0)),
      rotationY(T(0)),
      rotationZ(T(0)),
      scaleX(T(1)),
      scaleY(T(1)),
      scaleZ(T(1)) {}

template <typename T>
void Object<T>::updateModel() {
    Matrix<T> turn = Matrix<T>::rotationZ4(rotationZ) * Matrix<T>::rotationY4(rotationY) * Matrix<T>::rotationX4(rotationX);
    Matrix<T> size = Matrix<T>::scale4(scaleX, scaleY, scaleZ);
    model = Matrix<T>::translation4(positionX, positionY, positionZ) * turn * size;
}

template <typename T>
Mesh<T>& Object<T>::mesh() {
    return localMesh;
}

template <typename T>
const Matrix<T>& Object<T>::modelMatrix() const {
    return model;
}

template <typename T>
void Object<T>::setPosition(T x, T y, T z) {
    positionX = x;
    positionY = y;
    positionZ = z;
    updateModel();
}

template <typename T>
void Object<T>::position(T& x, T& y, T& z) const {
    x = positionX;
    y = positionY;
    z = positionZ;
}

template <typename T>
void Object<T>::setRotation(T xRadians, T yRadians, T zRadians) {
    rotationX = xRadians;
    rotationY = yRadians;
    rotationZ = zRadians;
    updateModel();
}

template <typename T>
void Object<T>::rotation(T& xRadians, T& yRadians, T& zRadians) const {
    xRadians = rotationX;
    yRadians = rotationY;
    zRadians = rotationZ;
}

template <typename T>
void Object<T>::setScale(T sx, T sy, T sz) {
    scaleX = sx;
    scaleY = sy;
    scaleZ = sz;
    updateModel();
}

template <typename T>
void Object<T>::scale(T& sx, T& sy, T& sz) const {
    sx = scaleX;
    sy = scaleY;
    sz = scaleZ;
}

#endif //_OBJECT_HPP_
