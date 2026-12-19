#include <chrono>
#include <cstdio>
#include <iostream>

#include "lab2_angem.hpp"

void addCubeMesh(Object<double>& object) {
    PointVector<double> normal(0.0, 0.0, 1.0, 0.0);
    object.mesh().addVertex(PointVector<double>(-1.0, -1.0, -1.0), normal);
    object.mesh().addVertex(PointVector<double>(1.0, -1.0, -1.0), normal);
    object.mesh().addVertex(PointVector<double>(1.0, 1.0, -1.0), normal);
    object.mesh().addVertex(PointVector<double>(-1.0, 1.0, -1.0), normal);
    object.mesh().addVertex(PointVector<double>(-1.0, -1.0, 1.0), normal);
    object.mesh().addVertex(PointVector<double>(1.0, -1.0, 1.0), normal);
    object.mesh().addVertex(PointVector<double>(1.0, 1.0, 1.0), normal);
    object.mesh().addVertex(PointVector<double>(-1.0, 1.0, 1.0), normal);
    object.mesh().addFace(4, 5, 6);
    object.mesh().addFace(4, 6, 7);
    object.mesh().addFace(1, 0, 3);
    object.mesh().addFace(1, 3, 2);
    object.mesh().addFace(5, 1, 2);
    object.mesh().addFace(5, 2, 6);
    object.mesh().addFace(0, 4, 7);
    object.mesh().addFace(0, 7, 3);
    object.mesh().addFace(3, 7, 6);
    object.mesh().addFace(3, 6, 2);
    object.mesh().addFace(0, 1, 5);
    object.mesh().addFace(0, 5, 4);
}

void cubePose(int frame, int frameCount, double& scale, double& angle) {
    const double fullTurn = pi * 2.0;
    double scaleStart = 0.5;
    double scaleEnd = 1.5;
    int growCount = frameCount / 3;
    int spinCount = frameCount / 3;
    int spinStart = growCount;
    int shrinkStart = growCount + spinCount;
    if (frame < spinStart) {
        double t = 1.0 * frame / growCount;
        scale = scaleStart + (scaleEnd - scaleStart) * t;
        angle = fullTurn * t;
        return;
    }
    if (frame < shrinkStart) {
        double t = 1.0 * (frame - spinStart) / spinCount;
        scale = scaleEnd;
        angle = fullTurn + fullTurn * t;
        return;
    }
    int shrinkCount = frameCount - shrinkStart;
    double t = 1.0;
    if (shrinkCount > 1)
        t = 1.0 * (frame - shrinkStart) / (shrinkCount - 1);
    scale = scaleEnd + (scaleStart - scaleEnd) * t;
    angle = fullTurn * 2.0 + fullTurn * t;
}

int testCube(int a, int frameCount, double cameraX, double cameraY, double cameraZ, double lookX, double lookY, double lookZ) {
    if (a <= 0 || frameCount < 3) {
        std::cout << "frame size or count is invalid\n";
        return 0;
    }
    if (clearFramesFolder("frames") == 0)
        return 0;
    setGifFileName("rotatingCube.gif");

    Object<double> object;
    addCubeMesh(object);
    Matrix<int> colourBuffer(a, a * 3);
    Matrix<double> depthBuffer(a, a);
    double side = a;
    const int faceColours[12][3] = {
        {176, 196, 216},
        {176, 196, 216},
        {216, 176, 156},
        {216, 176, 156},
        {168, 196, 168},
        {168, 196, 168},
        {196, 176, 206},
        {196, 176, 206},
        {206, 206, 156},
        {206, 206, 156},
        {156, 186, 196},
        {156, 186, 196}
    };
    std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();
    for (int frame = 0; frame < frameCount; frame++) {
        clearFrame(colourBuffer, depthBuffer, a);
        double scale;
        double angle;
        cubePose(frame, frameCount, scale, angle);
        object.setScale(scale, scale, scale);
        object.setRotation(0.0, angle, 0.0);
        Mesh<double> screen = mvpPipeline(object, side, side, cameraX, cameraY, cameraZ, lookX, lookY, lookZ);
        if (drawMeshEdges(colourBuffer, depthBuffer, a, screen, faceColours, 12) == 0)
            return 0;
        char fileName[64];
        std::snprintf(fileName, sizeof(fileName), "frames/frame_%03d.ppm", frame);
        if (makeFrame(colourBuffer, a, fileName) == 0)
            return 0;
    }
    std::chrono::steady_clock::time_point finished = std::chrono::steady_clock::now();
    double milliseconds = std::chrono::duration<double, std::milli>(finished - started).count();
    std::cout << "--Render Info:-- \n";
    std::cout << "frames: " << frameCount << "\n";
    std::cout << "triangles: " << object.mesh().faceCount() << "\n";
    std::cout << "Average time per frame: " << milliseconds / frameCount << " ms\n";
    return 1;
}
