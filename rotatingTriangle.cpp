#include <cmath>
#include <cstdio>
#include <iostream>

#include "lab2_angem.hpp"

int testRotatingTriangle(int a, int frameCount, double cameraX, double cameraY, double cameraZ, double lookX, double lookY, double lookZ) {
    if (a <= 0 || frameCount <= 0) {
        std::cout << "frame size or count is invalid\n";
        return 0;
    }
    if (clearFramesFolder("frames") == 0)
        return 0;

    Object<double> object;
    object.mesh().addVertex(PointVector<double>(-1.5, -1.2, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addVertex(PointVector<double>(1.5, -1.2, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addVertex(PointVector<double>(0.0, 1.6, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addFace(0, 1, 2);

    Matrix<int> pixels(a, a * 3);
    Matrix<double> depthBuffer(a, a);
    double fullTurn = std::acos(-1.0) * 2.0;
    double side = a;
    for (int frame = 0; frame < frameCount; frame++) {
        clearFrame(pixels, depthBuffer, a);
        double angle = fullTurn * frame / frameCount;
        object.setRotation(0.0, angle, 0.0);
        Mesh<double> screen = mvpPipeline(object, side, side, cameraX, cameraY, cameraZ, lookX, lookY, lookZ);
        if (drawMeshEdges(pixels, depthBuffer, a, screen) == 0)
            return 0;
        char fileName[64];
        std::snprintf(fileName, sizeof(fileName), "frames/frame_%03d.png", frame);
        if (makeFrame(pixels, a, fileName) == 0)
            return 0;
    }
    std::cout << "saved " << frameCount << " frames into frames\n";
    return 1;
}
