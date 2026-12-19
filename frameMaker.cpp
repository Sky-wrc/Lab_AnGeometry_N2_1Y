#include <cstdio>
#include <filesystem>
#include <iostream>

#include "lab2_angem.hpp"

char gifName[64] = "";

void setGifFileName(const char* name) {
    if (name == nullptr) {
        gifName[0] = '\0';
        return;
    }
    std::snprintf(gifName, sizeof(gifName), "%s", name);

}

const char* gifFileName() {
    return gifName;
}

int makeFrame(const Matrix<int>& colourBuffer, int a, const char* fileName) {
    FILE* file = std::fopen(fileName, "wb");
    std::fprintf(file, "P6\n%d %d\n255\n", a, a);
    unsigned char* row = new unsigned char[(size_t)a * 3];
    for (int y = 0; y < a; y++) {
        for (int x = 0; x < a * 3; x++) {
            int value = colourBuffer[y][x];
            if (value < 0)
                value = 0;
            if (value > 255)
                value = 255;
            row[x] = (unsigned char)value;
        }
        std::fwrite(row, 1, (size_t)a * 3, file);
    }
    delete[] row;
    std::fclose(file);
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

void clearFrame(Matrix<int>& colourBuffer, Matrix<double>& depthBuffer, int a) {
    for (int y = 0; y < a; y++) {
        for (int x = 0; x < a; x++) {
            depthBuffer[y][x] = 2.0;
            colourBuffer[y][3 * x] = 255;
            colourBuffer[y][3 * x + 1] = 255;
            colourBuffer[y][3 * x + 2] = 255;
        }
    }
}

