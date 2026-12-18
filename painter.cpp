#include <cstdlib>
#include <iostream>
#include <stack>

#include "lab2_angem.hpp"

void paintPixel(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, int x, int y, double z) {
    if (x < 0 || y < 0 || x >= a || y >= a)
        return;
    if (z >= depthBuffer[y][x])
        return;
    depthBuffer[y][x] = z;
    colourBuffer[y][3 * x] = 0;
    colourBuffer[y][3 * x + 1] = 0;
    colourBuffer[y][3 * x + 2] = 0;
}

int drawLineBresenham(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, int xStart, int yStart, double zStart, int xEnd, int yEnd, double zEnd) {
    int dx = std::abs(xEnd - xStart);
    int dy = std::abs(yEnd - yStart);
    int xCur = xStart;
    int yCur = yStart;
    int stepX = xStart < xEnd ? 1 : -1;
    int stepY = yStart < yEnd ? 1 : -1;
    int decision = dx - dy;
    int steps = dx > dy ? dx : dy;
    int stepIndex = 0;
    while (true) {
        double zCur = zStart;
        if (steps > 0)
            zCur = zStart + (zEnd - zStart) * stepIndex / steps;
        paintPixel(colourBuffer, depthBuffer, a, xCur, yCur, zCur);
        if (xCur == xEnd && yCur == yEnd)
            break;
        int previous = decision;
        if (previous * 2 + dy > 0) {
            decision -= dy;
            xCur += stepX;
        }
        if (previous * 2 - dx < 0) {
            yCur += stepY;
            decision += dx;
        }
        stepIndex++;
        if (stepIndex > steps) {
            std::cout << "line did not reach the end\n";
            return 0;
        }
    }
    return 1;
}

int drawMeshEdges(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen) {
    for (size_t faceIndex = 0; faceIndex < screen.faceCount(); faceIndex++) {
        size_t i0;
        size_t i1;
        size_t i2;
        screen.face(faceIndex, i0, i1, i2);
        PointVector<double> p0 = screen.vertex(i0).position;
        PointVector<double> p1 = screen.vertex(i1).position;
        PointVector<double> p2 = screen.vertex(i2).position;
        if (drawLineBresenham(colourBuffer, depthBuffer, a, p0.x, p0.y, p0.z, p1.x, p1.y, p1.z) == 0)
            return 0;
        if (drawLineBresenham(colourBuffer, depthBuffer, a, p1.x, p1.y, p1.z, p2.x, p2.y, p2.z) == 0)
            return 0;
        if (drawLineBresenham(colourBuffer, depthBuffer, a, p2.x, p2.y, p2.z, p0.x, p0.y, p0.z) == 0)
            return 0;
    }
    return 1;
}
