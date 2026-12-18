#include <cstdio>
#include <filesystem>
#include <iostream>

#include "lab2_angem.hpp"

int makeFrame(const Matrix<int>& pixels, int a, const char* fileName) {
    if (a <= 0 || pixels.rows() != static_cast<size_t>(a) || pixels.cols() != static_cast<size_t>(a) * 3) {
        std::cout << "pixel matrix size mismatch\n";
        return 0;
    }
    size_t pixelCount = static_cast<size_t>(a) * static_cast<size_t>(a) * 3;
    unsigned char* image = new unsigned char[pixelCount];
    size_t k = 0;
    for (int y = 0; y < a; y++) {
        for (int x = 0; x < a * 3; x++) {
            int value = pixels[y][x];
            if (value < 0)
                value = 0;
            if (value > 255)
                value = 255;
            image[k] = static_cast<unsigned char>(value);
            k++;
        }
    }
    int written = stbi_write_png(fileName, a, a, 3, image, a * 3);
    delete[] image;
    if (written == 0) {
        std::cout << "frame was not saved\n";
        return 0;
    }
    return 1;
}

int clearFramesFolder(const char* folder) {
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    if (error) {
        std::cout << "frames folder was not created\n";
        return 0;
    }
    while (true) {
        std::filesystem::directory_iterator it(folder, error);
        if (error || it == std::filesystem::directory_iterator())
            break;
        std::filesystem::remove_all(it->path(), error);
        if (error) {
            std::cout << "frame file was not removed\n";
            return 0;
        }
    }
    return 1;
}

void clearFrame(Matrix<int>& pixels, Matrix<double>& depthBuffer, int a) {
    for (int y = 0; y < a; y++) {
        for (int x = 0; x < a; x++) {
            depthBuffer[y][x] = 2.0;
            pixels[y][3 * x] = 255;
            pixels[y][3 * x + 1] = 255;
            pixels[y][3 * x + 2] = 255;
        }
    }
}

