#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "lab2_angem.hpp"

#include <cmath>
#include <iostream>

//
template <typename T>
Matrix<T> createViewMatrix(T eyeX, T eyeY, T eyeZ, T dirX, T dirY, T dirZ) {
    Matrix<T> forward = Matrix<T>::directionV4(dirX, dirY, dirZ);
    if (lengthVectorV4(forward) == T(0)) {
        std::cout << "look direction is zero\n";
        forward = Matrix<T>::directionV4(T(0), T(0), T(-1));
    }
    forward = normalizedVectorV4(forward);
    Matrix<T> zaxis = Matrix<T>::directionV4(-forward[0][0], -forward[1][0], -forward[2][0]);
    Matrix<T> up = Matrix<T>::directionV4(T(0), T(1), T(0));
    Matrix<T> xaxis = crossProductV4(up, zaxis);
    if (lengthVectorV4(xaxis) == T(0)) {
        up = Matrix<T>::directionV4(T(0), T(0), T(1));
        xaxis = crossProductV4(up, zaxis);
    }
    xaxis = normalizedVectorV4(xaxis);
    Matrix<T> yaxis = crossProductV4(zaxis, xaxis);
    Matrix<T> view(4, 4);
    view[0][0] = xaxis[0][0];
    view[0][1] = xaxis[1][0];
    view[0][2] = xaxis[2][0];
    view[0][3] = -(xaxis[0][0] * eyeX + xaxis[1][0] * eyeY + xaxis[2][0] * eyeZ);
    view[1][0] = yaxis[0][0];
    view[1][1] = yaxis[1][0];
    view[1][2] = yaxis[2][0];
    view[1][3] = -(yaxis[0][0] * eyeX + yaxis[1][0] * eyeY + yaxis[2][0] * eyeZ);
    view[2][0] = zaxis[0][0];
    view[2][1] = zaxis[1][0];
    view[2][2] = zaxis[2][0];
    view[2][3] = -(zaxis[0][0] * eyeX + zaxis[1][0] * eyeY + zaxis[2][0] * eyeZ);
    view[3][3] = T(1);
    return view;
}

template <typename T>
Matrix<T> createProjectionMatrix(T screenWidth, T screenHeight) {
    if (screenHeight == T(0)) {
        std::cout << "screen size is zero\n";
        return Matrix<T>(4, 4);
    }
    T aspect = screenWidth / screenHeight;
    T pi = std::acos(T(-1));
    return Matrix<T>::perspective4(pi / T(2), aspect, T(1), T(10));
}

template <typename T>
Mesh<T> mvpPipeline(Object<T>& object, T screenWidth, T screenHeight, T cameraX, T cameraY, T cameraZ, T lookX, T lookY, T lookZ) {
    Mesh<T> screenMesh;
    Mesh<T>& mesh = object.mesh();
    Matrix<T> model = object.modelMatrix();
    Matrix<T> view = createViewMatrix<T>(cameraX, cameraY, cameraZ, lookX, lookY, lookZ);
    Matrix<T> projection = createProjectionMatrix<T>(screenWidth, screenHeight);
    if (model.rows() != 4 || model.cols() != 4 || view.rows() != 4 || view.cols() != 4 || projection.rows() != 4 || projection.cols() != 4) {
        std::cout << "MVP matrices must be 4x4\n";
        return screenMesh;
    }
    if (screenWidth == T(0) || screenHeight == T(0)) {
        std::cout << "screen size is zero\n";
        return screenMesh;
    }
    for (size_t i = 0; i < mesh.vertexCount(); i++) {
        PointVector<T> position = mesh.vertex(i).position;
        PointVector<T> normal = mesh.vertex(i).normal;
        Matrix<T> local = Matrix<T>::fromPointVector(position);
        Matrix<T> world = model * local;
        Matrix<T> eye = view * world;
        Matrix<T> clip = projection * eye;
        if (clip.rows() != 4 || clip[3][0] == T(0)) {
            std::cout << "w is zero\n";
            screenMesh.addVertex(PointVector<T>(T(0), T(0), T(0), T(0)), normal);
            continue;
        }
        Matrix<T> ndc = perspectiveDivideV4(clip);
        Matrix<T> screenColumn(4, 1);
        screenColumn[0][0] = std::round((ndc[0][0] + T(1)) * screenWidth / T(2));
        screenColumn[1][0] = std::round((T(1) - ndc[1][0]) * screenHeight / T(2));
        screenColumn[2][0] = ndc[2][0];
        screenColumn[3][0] = T(1);
        screenMesh.addVertex(PointVector<T>::fromColumn(screenColumn), normal);
    }
    for (size_t f = 0; f < mesh.faceCount(); f++) {
        size_t i0;
        size_t i1;
        size_t i2;
        mesh.face(f, i0, i1, i2);
        screenMesh.addFace(i0, i1, i2);
    }
    return screenMesh;
}

template Mesh<double> mvpPipeline(Object<double>& object, double screenWidth, double screenHeight, double cameraX, double cameraY, double cameraZ, double lookX, double lookY, double lookZ);
