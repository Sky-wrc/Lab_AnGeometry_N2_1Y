#include <cstdio>
#include <iostream>

#include "lab2_angem.hpp"

bool readYes() {
    char answer;
    if (!(std::cin >> answer))
        return false;
    std::cin.ignore(100000, '\n');
    switch (answer) {
    case 'y':
    case 'Y':
        return true;
    default:
        return false;
    }
}

void askToChangeThree(const char* label, double& x, double& y, double& z) {
    std::cout << label << ": " << x << " " << y << " " << z << ". Change it? (y/n) ";
    if (!readYes())
        return;
    std::cout << "Enter three numbers separated by spaces: ";
    double nextX;
    double nextY;
    double nextZ;
    if (!(std::cin >> nextX >> nextY >> nextZ)) {
        std::cout << "Could not read three numbers, previous value kept\n";
        std::cin.clear();
        std::cin.ignore(100000, '\n');
        return;
    }
    std::cin.ignore(100000, '\n');
    x = nextX;
    y = nextY;
    z = nextZ;
}

void showMenu() {
    std::cout << "Main menu\n";
    std::cout << "1. Change camera position\n";
    std::cout << "2. Change look direction\n";
    std::cout << "3. Clear the frames folder\n";
    std::cout << "4. Render the rotating triangle\n";
    std::cout << "5. Render the cube\n";
    std::cout << "6. Create gif file from frames\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

int main() {
    std::cout << "Welcome to lab 2 in Geometry!\n";
    double cameraX = 2.0;
    double cameraY = 3.0;
    double cameraZ = 5.0;
    double lookX = -2.0;
    double lookY = -3.0;
    double lookZ = -5.0;
    // askToChangeThree("Camera position", cameraX, cameraY, cameraZ);
    // askToChangeThree("Look direction", lookX, lookY, lookZ);
    while (true) {
        showMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof())
                return 0;
            std::cout << "No such menu item\n";
            std::cin.clear();
            std::cin.ignore(100000, '\n');
            continue;
        }
        std::cin.ignore(100000, '\n');
        switch (choice) {
        case 1:
            askToChangeThree("Camera position", cameraX, cameraY, cameraZ);
            break;
        case 2:
            askToChangeThree("Look direction", lookX, lookY, lookZ);
            break;
        case 3:
        {
            if (clearFramesFolder("frames") == 0)
                return 1;
            std::cout << "frames folder cleared\n";
            break;
        }
       case 4:
            if (testRotatingTriangle(256, 36, cameraX, cameraY, cameraZ, lookX, lookY, lookZ) == 0)
                return 1;
            break;
        case 5:
            if (testCube(256, 180, cameraX, cameraY, cameraZ, lookX, lookY, lookZ) == 0)
                return 1;
            break;
        case 6:
        {
            if (gifFileName()[0] == '\0') {
                std::cout << "gif name was not set\n";
                break;
            }
            if (std::system("ffmpeg -y -framerate 12 -i frames/frame_%03d.ppm -vf palettegen -update 1 frames/palette.png") != 0) {
                std::cout << "ffmpeg did not build the palette\n";
                return 1;
            }
            char gifCommand[256];
            std::snprintf(gifCommand, sizeof(gifCommand), "ffmpeg -y -framerate 12 -i frames/frame_%%03d.ppm -i frames/palette.png -lavfi paletteuse -loop 0 %s", gifFileName());
            if (std::system(gifCommand) != 0) {
                std::cout << "ffmpeg did not write the gif\n";
                return 1;
            }
            std::cout << "gif saved as " << gifFileName() << "\n";
            break;
        }
        case 0:
            return 0;
        default:
            std::cout << "No such menu item\n";
            break;
        }
    }
}
