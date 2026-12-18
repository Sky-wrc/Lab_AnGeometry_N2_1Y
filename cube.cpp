#include <cmath>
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
    double fullTurn = std::acos(-1.0) * 2.0;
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

    Object<double> object;
    addCubeMesh(object);
    Matrix<int> pixels(a, a * 3);
    Matrix<double> depthBuffer(a, a);
    double side = a;
    for (int frame = 0; frame < frameCount; frame++) {
        clearFrame(pixels, depthBuffer, a);
        double scale;
        double angle;
        cubePose(frame, frameCount, scale, angle);
        object.setScale(scale, scale, scale);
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
