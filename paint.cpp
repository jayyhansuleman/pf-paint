#include "myfuncs.h"
#include "picture.h"
#include "helper.h"
#include "my_colours.h"
#include "reqfuncs.h"

#include <iostream>
#include <fstream>

#include <cstdlib>
#include <ctime>
#include <vector>

#include <raylib.h>

using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
            // MAX SIZE 1000*1000
int main() {
    img.W = 600;
    img.H = 500;

    Position pos;
    Position start;
    Position end;
    Position A, B, C;

    colour current_col = my_black;

    bool first = false;
    bool ColourPickerMode = false;
    bool RectangleMode = false;
    bool TriangleMode = false;
    bool FillMode = false;

    int y = 0;
    int x = 0;
    while (x < img.W) {
        while (y < img.H) {
            img.pic[y][x][r] = 255;
            img.pic[y][x][g] = 255;
            img.pic[y][x][b] = 255;
            y ++;
        }
        y = 0;
        x++;
    }
    x = 0;
    while (x < img.W) {
        while (y < 100) {
            if (x >= 0 || y >= 0 || x < img.W || y < img.H) {
                img.pic[y][x][r] = 0;
                img.pic[y][x][g] = 0;
                img.pic[y][x][b] = 0;
            }
            y += 1;
        }
        y = 0;
        x += 1;
    }
    x = 10;
    y = 10;
    while (x < 60) {
        while (y < 80) {
            if (x >= 0 || y >= 0 || x < img.W || y < img.H) {
                img.pic[y][x][r] = 178;
                img.pic[y][x][g] = 178;
                img.pic[y][x][b] = 178;
            }
            y += 1;
        }
        y = 10;
        x += 1;
    }
    y = 15;
    x = 15;
    while (x < 55) {
        while (y < 35) {
            if (x >= 0 || y >= 0 || x < img.W || y < img.H) {
                img.pic[y][x][r] = 255;
                img.pic[y][x][g] = 0;
                img.pic[y][x][b] = 0;
            }
            y += 1;
        }
        while (y < 55) {
            if (x >= 0 || y >= 0 || x < img.W || y < img.H) {
                img.pic[y][x][r] = 0;
                img.pic[y][x][g] = 255;
                img.pic[y][x][b] = 0;
            }
            y += 1;
        }
        while (y < 75) {
            if (x >= 0 || y >= 0 || x < img.W || y < img.H) {
                img.pic[y][x][r] = 0;
                img.pic[y][x][g] = 0;
                img.pic[y][x][b] = 255;
            }
            y += 1;
        }
        y = 15;
        x += 1;
    }
    Picture original = img;
    Picture temp = img;

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds at colour rgb "
                << (int)img.pic[pos.y][pos.x][r] << ", " << (int)img.pic[pos.y][pos.x][g] << ", " 
                << (int)img.pic[pos.y][pos.x][b] << "\n";
        }
        if (!ColourPickerMode && is_mouse_left_down() && get_mouse_pos().x >= 10 && get_mouse_pos().x < 60 && get_mouse_pos().y >= 10 && get_mouse_pos().y < 80) {
            temp = img;
            colourPicker(img);
            ColourPickerMode = true;
        }
        if (ColourPickerMode) {
            if (is_key_pressed(257)) {
                cout << "COlour picked\n";
                pos = get_mouse_pos();
                current_col = {(int)img.pic[pos.y][pos.x][g],(int)img.pic[pos.y][pos.x][b],(int)img.pic[pos.y][pos.x][r]};
                img = temp;
                ColourPickerMode ^= ColourPickerMode;
                cout << img.H << img.W;
            }
            if (is_key_pressed(256)) {
                cout << "Leaving Colour Picker Mode\n";
                img = temp;
                ColourPickerMode ^= ColourPickerMode;
            }
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_key_down(32)) {
            pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][r] = current_col.r;
                        img.pic[py][px][g] = current_col.g;
                        img.pic[py][px][b] = current_col.b;
                    }
                    dx++;
                }
                dy++;
            }
        }
        if (is_key_pressed('R')) {
            RectangleMode = true;
            cout << "ENTERED RECTANGLE MODE\n";
        }
        if (is_key_pressed('T')) {
            TriangleMode = true;
            cout << "ENTERED TRIANGLE MODE\n";
        }
        if (TriangleMode && is_key_pressed('A')) {
            A = get_mouse_pos();
            cout << "Got first\n";
        }
        if (TriangleMode && is_key_pressed('B')) {
            B = get_mouse_pos();
            cout << "Got sec\n";
        }
        if (TriangleMode && is_key_pressed('C')) {
            C = get_mouse_pos();
            cout << "Less go\n";
            triangle(img,A,B,C,current_col);
            //triangleFill(img, A, B, C, current_col);
            TriangleMode = false;
        }
        if (RectangleMode && is_key_pressed('A')) {
            A = get_mouse_pos();
            cout << "Got first\n";
        }
        if (RectangleMode && is_key_pressed('B')) {
            B = get_mouse_pos();
            cout << "Less go\n";
            rectangle(img,A,B,current_col);
            //triangleFill(img, A, B, C, current_col);
            RectangleMode = false;
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp myfuncs.cpp reqfuncs.cpp -o paint -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint

*/