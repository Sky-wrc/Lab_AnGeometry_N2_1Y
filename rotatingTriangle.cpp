#include <chrono>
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
    setGifFileName("rotatingTriangle.gif");

    Object<double> object;
    object.mesh().addVertex(PointVector<double>(-1.5, -1.2, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addVertex(PointVector<double>(1.5, -1.2, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addVertex(PointVector<double>(0.0, 1.6, 0.0), PointVector<double>(0.0, 0.0, 1.0, 0.0));
    object.mesh().addFace(0, 1, 2);

    Matrix<int> colourBuffer(a, a * 3);
    Matrix<double> depthBuffer(a, a);
    const double fullTurn = pi * 2.0;
    double side = a;
    const int faceColours[1][3] = {{176, 196, 216}};
    std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();
    for (int frame = 0; frame < frameCount; frame++) {
        clearFrame(colourBuffer, depthBuffer, a);
        double angle = fullTurn * frame / frameCount;
        object.setRotation(0.0, angle, 0.0);
        Mesh<double> screen = mvpPipeline(object, side, side, cameraX, cameraY, cameraZ, lookX, lookY, lookZ);
        if (drawMeshEdges(colourBuffer, depthBuffer, a, screen, faceColours, 1) == 0)
            return 0;
        char fileName[64];
        std::snprintf(fileName, sizeof(fileName), "frames/frame_%03d.ppm", frame);
        if (makeFrame(colourBuffer, a, fileName) == 0)
            return 0;
    }
    std::chrono::steady_clock::time_point finished = std::chrono::steady_clock::now();
    double milliseconds = std::chrono::duration<double, std::milli>(finished - started).count();
    std::cout << "frames: " << frameCount << "\n";
    std::cout << "triangles: " << object.mesh().faceCount() << "\n";
    std::cout << "time per frame: " << milliseconds / frameCount << " ms\n";
    return 1;
}
