#include "myfuncs.h"
#include "picture.h"
#include "helper.h"
#include "my_colours.h"
#include "reqfuncs.h"

#include <iostream>
#include <fstream>

#include <raylib.h>

using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
            // MAX SIZE 1000*1000
int main() {
    img.W = 600;
    img.H = 500;

    Position pos;
    Position point[12] = {};
    int points = 0;
    int p = 0;

    colour current_col = my_black;

    bool ColourPickerMode = false;
    bool lineMode = false;
    bool circleMode = false;
    bool arcMode = false;
    bool triangleMode = false;
    bool rectangleMode = false;
    bool shapeMode = false;
    bool read_numberMode = false;
    bool cropMode = false;
    bool textMode = false;
    //if (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode)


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
                << " at colour rgb "
                << (int)img.pic[pos.y][pos.x][r] << ", " << (int)img.pic[pos.y][pos.x][g] << ", " 
                << (int)img.pic[pos.y][pos.x][b] << "\n";
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_mouse_left_down() && get_mouse_pos().x >= 10 && get_mouse_pos().x < 60 && get_mouse_pos().y >= 10 && get_mouse_pos().y < 80) {
            temp = img;
            colourPicker(img);
            ColourPickerMode = true;
        }
        if (ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) {
            if (is_key_pressed(257)) {
                cout << "COlour picked\n";
                pos = get_mouse_pos();
                current_col = {(int)img.pic[pos.y][pos.x][g],(int)img.pic[pos.y][pos.x][b],(int)img.pic[pos.y][pos.x][r]};
                img = temp;
                ColourPickerMode ^= ColourPickerMode;
            }
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_mouse_left_down()) {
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
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('A')) {
            lineMode = true;
            cout << "Go to points between which you want to draw line, position mouse and press P\n";
            points = 2;
            p = 0;
        }
        if (lineMode) {
            if (is_key_pressed('P')) {
                point[p] = get_mouse_pos();
                cout << "Got point\n";
                p += 1;
            }
            if (p == points) {
                line(img, point[0], point[1], current_col);
            
                lineMode = false;
            }
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('S')) {
            rectangleMode = true;
            cout << "Go to points between which you want to draw the rectangle's diagonal line, position mouse and press P\n";
            points = 2;
            p = 0;
        }
        if (rectangleMode) {
            if (is_key_pressed('P')) {
                point[p] = get_mouse_pos();
                p += 1;
            }
            if (p == points) {
                rectangle(img,point[0], point[1], current_col);
                rectangleMode = false;
            }
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('D')) {
            triangleMode = true;
            cout << "Go to points at 3 vertices of triangle, position mouse and press P\n";
            p = 0;
            points = 3;
        }
        if (triangleMode) {
            if (is_key_pressed('P')) {
                point[p] = get_mouse_pos();
                p += 1;
            }
            if (p == points) {
                triangle(img, point, current_col);
                triangleMode = false;
            }
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('F')) {
            circleMode = true;
            cout << "Go to points between which you want diameter of circle, position mouse and press P\n";
            p = 0;
            points = 2;
        }
        if (circleMode) {
            if (is_key_pressed('P')) {
                point[p] = get_mouse_pos();
                p += 1;
            }
            if (p == points) {
                circle(img, point[0], point[1], current_col);
                circleMode = false;
            }
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('G')) {
            arcMode = true;
            cout << "Go to points between which you want the two points the arc to be between, and a third point in direction relative you want arc, position mouse and press P\n";
            p = 0;
            points = 3;
        }
        if (arcMode && (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode)) {
            if (is_key_pressed('P')) {
                point[p] = get_mouse_pos();
                p += 1;
            }
            if (p == points) {
                arc(img, point, current_col);
                arcMode = false;
            }
        }


        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('H')) {
           grey(img);
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('J')) {
            red(img);
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('K')) {
            tintgreen(img);
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('L')) {
            tintblue(img);
        }
        
        
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('C')) {
            mirror(img);
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('V')) {
            temp = img;
            temp.H = img.H - 150;
            temp.W = img.W - 150;
            border(img, temp);
        }


        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('B')) {
            cropMode = true;
        }
        if (cropMode && (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !textMode)) {
            crop(img);
            cropMode = false;
        }

        
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('N')) {
            textMode = true;
        }
        if (textMode && (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode)) {
            text();
            textMode = false;
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('Z')) {
            read_numberMode = true;
        }
        if (read_numberMode && (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !cropMode && !textMode)) {
            read_number();
            read_numberMode = false;
        }
        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('X')) {
            shapeMode = true;
            p = 0;
        }
        if (shapeMode && (!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !read_numberMode && !cropMode && !textMode)) {
            shape(img, current_col);
            shapeMode = false;
        }

        if ((!ColourPickerMode && !lineMode && !circleMode && !arcMode && !triangleMode && !rectangleMode && !shapeMode && !read_numberMode && !cropMode && !textMode) && is_key_pressed('M')) {
            //draw bmp!
        }
        if (is_key_pressed(256)) {
            //ESC
            if (ColourPickerMode) {
                ColourPickerMode = false;
                cout << "Leaving Colour Picker Mode\n";
                img = temp;
            }
            if (lineMode) {
                lineMode = false;
            }
            if (circleMode) {
                circleMode = false;
            }
            if (arcMode) {
                arcMode = false;
            }
            if (triangleMode) {
                triangleMode = false;
            }
            if (rectangleMode) {
                rectangleMode = false;
            }
            if (shapeMode) {
                shapeMode = false;
            }
            if (read_numberMode) {
                read_numberMode = false;
            }
            if (cropMode) {
                cropMode = false;
            }
            if (textMode) {
                textMode = false;
            }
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