#include <cmath>
#include <cstdlib>
#include <iostream>

#include "lab2_angem.hpp"

void paintEdgePixel(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, int x, int y, double z) {
    if (x < 0 || y < 0 || x >= a || y >= a)
        return;
    if (z > depthBuffer[y][x] + 0.02)
        return;
    if (z < depthBuffer[y][x])
        depthBuffer[y][x] = z;
    colourBuffer[y][3 * x] = 0;
    colourBuffer[y][3 * x + 1] = 0;
    colourBuffer[y][3 * x + 2] = 0;
}

void paintPixel(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, int x, int y, double z, int red, int green, int blue) {
    if (x < 0 || y < 0 || x >= a || y >= a)
        return;
    if (z >= depthBuffer[y][x])
        return;
    depthBuffer[y][x] = z;
    colourBuffer[y][3 * x] = red;
    colourBuffer[y][3 * x + 1] = green;
    colourBuffer[y][3 * x + 2] = blue;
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
        paintEdgePixel(colourBuffer, depthBuffer, a, xCur, yCur, zCur);
        if (xCur == xEnd && yCur == yEnd)
            break;
        int previous = decision;
        int previousX = xCur;
        int previousY = yCur;
        if (previous * 2 + dy > 0) {
            decision -= dy;
            xCur += stepX;
        }
        if (previous * 2 - dx < 0) {
            yCur += stepY;
            decision += dx;
        }
        if (xCur != previousX && yCur != previousY)
            paintEdgePixel(colourBuffer, depthBuffer, a, previousX, yCur, zCur);
        stepIndex++;
        if (stepIndex > steps) {
            std::cout << "line did not reach the end\n";
            return 0;
        }
    }
    return 1;
}

void screenFaceNormal(Mesh<double>& screen, int frameSize, size_t i0, size_t i1, size_t i2, double& nx, double& ny, double& nz) {
    PointVector<double> p0 = screen.vertex(i0).position;
    PointVector<double> p1 = screen.vertex(i1).position;
    PointVector<double> p2 = screen.vertex(i2).position;
    double half = frameSize / 2.0;
    double ax = (p1.x - p0.x) / half;
    double ay = (p0.y - p1.y) / half;
    double az = p1.z - p0.z;
    double bx = (p2.x - p0.x) / half;
    double by = (p0.y - p2.y) / half;
    double bz = p2.z - p0.z;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
}

bool normalsParallel(double ax, double ay, double az, double bx, double by, double bz) {
    double sProduct = ax * bx + ay * by + az * bz;
    double lenA = std::sqrt(ax * ax + ay * ay + az * az);
    double lenB = std::sqrt(bx * bx + by * by + bz * bz);
    if (lenA == 0.0 || lenB == 0.0)
        return false;
    double cosine = sProduct / (lenA * lenB);
    if (cosine < 0.0)
        cosine = -cosine;
    return cosine > std::cos(pi / 6.0);
}
// /
bool edgeIsFaceDiagonal(Mesh<double>& screen, int frameSize, size_t faceIndex, size_t edgeFrom, size_t edgeTo) {
    size_t i0;
    size_t i1;
    size_t i2;
    screen.face(faceIndex, i0, i1, i2);
    double faceNormalX;
    double faceNormalY;
    double faceNormalZ;
    screenFaceNormal(screen, frameSize, i0, i1, i2, faceNormalX, faceNormalY, faceNormalZ);
    for (size_t other = 0; other < screen.faceCount(); other++) {
        if (other == faceIndex)
            continue;
        size_t j0;
        size_t j1;
        size_t j2;
        screen.face(other, j0, j1, j2);
        bool otherHasEdge =
            (j0 == edgeFrom && j1 == edgeTo) || (j0 == edgeTo && j1 == edgeFrom) ||
            (j1 == edgeFrom && j2 == edgeTo) || (j1 == edgeTo && j2 == edgeFrom) ||
            (j2 == edgeFrom && j0 == edgeTo) || (j2 == edgeTo && j0 == edgeFrom);
        if (!otherHasEdge)
            continue;
        double otherNormalX;
        double otherNormalY;
        double otherNormalZ;
        screenFaceNormal(screen, frameSize, j0, j1, j2, otherNormalX, otherNormalY, otherNormalZ);
        if (normalsParallel(faceNormalX, faceNormalY, faceNormalZ, otherNormalX, otherNormalY, otherNormalZ))
            return true;
    }
    return false;
}

double edgeOrient(double ax, double ay, double bx, double by, double cx, double cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); // ab * ac = S/2
}

bool faceIsBackFacing(PointVector<double> p0, PointVector<double> p1, PointVector<double> p2) {
    double cross = (p1.x - p0.x) * (p0.y - p2.y) - (p0.y - p1.y) * (p2.x - p0.x); // -(p0p1 x p0p2)
    return cross <= 0.0;
}

int drawEdgeUnlessDiagonal(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen, size_t faceIndex, PointVector<double> from, PointVector<double> to, size_t fromIndex, size_t toIndex) {
    if (edgeIsFaceDiagonal(screen, a, faceIndex, fromIndex, toIndex))
        return 1;
    return drawLineBresenham(colourBuffer, depthBuffer, a, from.x, from.y, from.z, to.x, to.y, to.z);
}

int drawMeshEdges(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen, const int faceColours[][3], size_t colourCount) {
    if (colourCount == 0) {
        std::cout << "face colours were not set\n";
        return 0;
    }
    if (fillMeshFaces(colourBuffer, depthBuffer, a, screen, faceColours, colourCount) == 0)
        return 0;
    for (size_t faceIndex = 0; faceIndex < screen.faceCount(); faceIndex++) {
        size_t i0;
        size_t i1;
        size_t i2;
        screen.face(faceIndex, i0, i1, i2);
        PointVector<double> p0 = screen.vertex(i0).position;
        PointVector<double> p1 = screen.vertex(i1).position;
        PointVector<double> p2 = screen.vertex(i2).position;
        if (faceIsBackFacing(p0, p1, p2))
            continue;
        if (drawEdgeUnlessDiagonal(colourBuffer, depthBuffer, a, screen, faceIndex, p0, p1, i0, i1) == 0)
            return 0;
        if (drawEdgeUnlessDiagonal(colourBuffer, depthBuffer, a, screen, faceIndex, p1, p2, i1, i2) == 0)
            return 0;
        if (drawEdgeUnlessDiagonal(colourBuffer, depthBuffer, a, screen, faceIndex, p2, p0, i2, i0) == 0)
            return 0;
    }
    return 1;
}

size_t groupRoot(size_t* group, size_t faceIndex) {
    while (group[faceIndex] != faceIndex)
        faceIndex = group[faceIndex];
    return faceIndex;
}

void fillTriangle(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, PointVector<double> p0, PointVector<double> p1, PointVector<double> p2, int red, int green, int blue) {
    double area = edgeOrient(p0.x, p0.y, p1.x, p1.y, p2.x, p2.y);
    if (area == 0.0)
        return;
    int x0 = (int)p0.x;
    int x1 = (int)p1.x;
    int x2 = (int)p2.x;
    int y0 = (int)p0.y;
    int y1 = (int)p1.y;
    int y2 = (int)p2.y;
    int minX = x0 < x1 ? x0 : x1;
    int maxX = x0 > x1 ? x0 : x1;
    int minY = y0 < y1 ? y0 : y1;
    int maxY = y0 > y1 ? y0 : y1;
    if (x2 < minX)
        minX = x2;
    if (x2 > maxX)
        maxX = x2;
    if (y2 < minY)
        minY = y2;
    if (y2 > maxY)
        maxY = y2;
    if (minX < 0)
        minX = 0;
    if (minY < 0)
        minY = 0;
    if (maxX >= a)
        maxX = a - 1;
    if (maxY >= a)
        maxY = a - 1;
    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            double px = x + 0.5;
            double py = y + 0.5;
            double w0 = edgeOrient(p1.x, p1.y, p2.x, p2.y, px, py);
            double w1 = edgeOrient(p2.x, p2.y, p0.x, p0.y, px, py);
            double w2 = edgeOrient(p0.x, p0.y, p1.x, p1.y, px, py);
            if (w0 * area < 0.0 || w1 * area < 0.0 || w2 * area < 0.0)
                continue;
            double weight = w0 + w1 + w2;
            if (weight == 0.0)
                continue;
            double z = (w0 * p0.z + w1 * p1.z + w2 * p2.z) / weight;
            paintPixel(colourBuffer, depthBuffer, a, x, y, z, red, green, blue);
        }
    }
}

int fillMeshFaces(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a, Mesh<double>& screen, const int faceColours[][3], size_t colourCount) {
    if (a <= 0 || colourCount == 0) {
        std::cout << "frame size or face colours are invalid\n";
        return 0;
    }
    size_t faceCount = screen.faceCount();
    if (faceCount == 0)
        return 1;
    size_t* group = new size_t[faceCount];
    for (size_t faceIndex = 0; faceIndex < faceCount; faceIndex++)
        group[faceIndex] = faceIndex;
    for (size_t faceIndex = 0; faceIndex < faceCount; faceIndex++) {
        size_t i0;
        size_t i1;
        size_t i2;
        screen.face(faceIndex, i0, i1, i2);
        PointVector<double> p0 = screen.vertex(i0).position;
        PointVector<double> p1 = screen.vertex(i1).position;
        PointVector<double> p2 = screen.vertex(i2).position;
        if (faceIsBackFacing(p0, p1, p2))
            continue;
        double faceNormalX;
        double faceNormalY;
        double faceNormalZ;
        screenFaceNormal(screen, a, i0, i1, i2, faceNormalX, faceNormalY, faceNormalZ);
        for (size_t other = faceIndex + 1; other < faceCount; other++) {
            size_t j0;
            size_t j1;
            size_t j2;
            screen.face(other, j0, j1, j2);
            PointVector<double> q0 = screen.vertex(j0).position;
            PointVector<double> q1 = screen.vertex(j1).position;
            PointVector<double> q2 = screen.vertex(j2).position;
            if (faceIsBackFacing(q0, q1, q2))
                continue;
            bool shared =
                ((i0 == j0 || i0 == j1 || i0 == j2) && (i1 == j0 || i1 == j1 || i1 == j2)) ||
                ((i1 == j0 || i1 == j1 || i1 == j2) && (i2 == j0 || i2 == j1 || i2 == j2)) ||
                ((i2 == j0 || i2 == j1 || i2 == j2) && (i0 == j0 || i0 == j1 || i0 == j2));
            if (!shared)
                continue;
            double otherNormalX;
            double otherNormalY;
            double otherNormalZ;
            screenFaceNormal(screen, a, j0, j1, j2, otherNormalX, otherNormalY, otherNormalZ);
            if (!normalsParallel(faceNormalX, faceNormalY, faceNormalZ, otherNormalX, otherNormalY, otherNormalZ))
                continue;
            size_t rootA = groupRoot(group, faceIndex);
            size_t rootB = groupRoot(group, other);
            if (rootA < rootB)
                group[rootB] = rootA;
            else
                group[rootA] = rootB;
        }
    }
    for (size_t faceIndex = 0; faceIndex < faceCount; faceIndex++) {
        size_t i0;
        size_t i1;
        size_t i2;
        screen.face(faceIndex, i0, i1, i2);
        PointVector<double> p0 = screen.vertex(i0).position;
        PointVector<double> p1 = screen.vertex(i1).position;
        PointVector<double> p2 = screen.vertex(i2).position;
        if (faceIsBackFacing(p0, p1, p2))
            continue;
        size_t colourIndex = groupRoot(group, faceIndex) % colourCount;
        int red = faceColours[colourIndex][0];
        int green = faceColours[colourIndex][1];
        int blue = faceColours[colourIndex][2];
        fillTriangle(colourBuffer, depthBuffer, a, p0, p1, p2, red, green, blue);
    }
    delete[] group;
    return 1;
}
