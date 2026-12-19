#ifndef _LAB2_ANGEM_HPP_
#define _LAB2_ANGEM_HPP_

#include <cstdlib>

#include "matrix.hpp"
#include "mesh.hpp"
#include "object.hpp"
#include "simpleObjects.hpp"

extern const double pi;

template <typename T>
Matrix<T> createViewMatrix(T eyeX, T eyeY, T eyeZ, T dirX, T dirY, T dirZ);

template <typename T>
Matrix<T> createProjectionMatrix(T screenWidth, T screenHeight);

template <typename T>
Mesh<T> mvpPipeline(Object<T>& object, T screenWidth, T screenHeight, T cameraX = T(2), T cameraY = T(3), T cameraZ = T(5), T lookX = T(-2), T lookY = T(-3), T lookZ = T(-5));

int drawLineBresenham(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, int xStart, int yStart, double zStart, int xEnd, int yEnd, double zEnd);
int drawMeshEdges(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen, const int faceColours[][3], size_t colourCount);
int fillMeshFaces(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen, const int faceColours[][3], size_t colourCount);
int makeFrame(const Matrix<int>& colourBuffer, int a, const char* fileName);
int clearFramesFolder(const char* folder);
void clearFrame(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a);
void setGifFileName(const char* name);
const char* gifFileName();
int testRotatingTriangle(int a, int frameCount, double cameraX, double cameraY, double cameraZ, double lookX, double lookY, double lookZ);
int testCube(int a, int frameCount, double cameraX, double cameraY, double cameraZ, double lookX, double lookY, double lookZ);
#endif //_LAB2_ANGEM_HPP_
