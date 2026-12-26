//Jayyhan Suleman BSCS26002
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

/*
stretch
scale
crop
circle
triangle
border
frame
mirror
text
shape
arc
read_number
tint
grey
red
*/

void line(Picture &img, Position start, Position end, colour col) {
    int y = 0;
    int x = 0;
    long long n = 0;
    int range = 300;

    cout << "Coordinates: (" << start.x << ", " << start.y << "), ("  << end.x << ", " << end.y << ")\n";
    Position greaters, lessers;
    if (start.x >= end.x) {
        greaters.x = start.x;
        lessers.x = end.x;
    }
    else {
        greaters.x = end.x;
        lessers.x = start.x;
    }
    if (start.y >= end.y) {
        greaters.y = start.y;
        lessers.y = end.y;
    }
    else {
        greaters.y = end.y;
        lessers.y = start.y;
    }
    x = lessers.x;
    y = lessers.y;
    while (x <= greaters.x) {
        while (y <= greaters.y) {
            n = ((start.y - end.y)*x)+((end.x - start.x)*y) - ((end.x*start.y) - (start.x*end.y));
            if (n > -1*range && n < range) {
                img.pic[y][x][g] =  col.g;
                img.pic[y][x][b] =  col.b;
                img.pic[y][x][r] =  col.r;
            }
            y += 1;
        }
        y = lessers.y;
        x += 1;
    }
} 

void rectangle(Picture &img, Position start, Position end, colour col) {
    Position greaters, lessers;
    if (start.x >= end.x) {
        greaters.x = start.x;
        lessers.x = end.x;
    }
    else {
        greaters.x = end.x;
        lessers.x = start.x;
    }
    if (start.y >= end.y) {
        greaters.y = start.y;
        lessers.y = end.y;
    }
    else {
        greaters.y = end.y;
        lessers.y = start.y;
    }
    int thickness, length;
    length = 1 + greaters.y - lessers.y;
    thickness = 1 + greaters.x - lessers.x;
    cout << "Length: " << length << "\nThickness: " << thickness << "\n";

    drawVerticalLine(img, lessers.x, greaters.y, length, thickness, col);
}

void triangle(Picture &img, Position At, Position Bt, Position Ct, colour col) {
    line(img, At, Bt, col);
    line(img, Ct, Bt, col);
    line(img, Ct, Bt, col);
}

void triangleFill(Picture &img, Position At, Position Bt, Position Ct, colour col) {
    //https://www.baeldung.com/cs/check-if-point-is-in-2d-triangle
    double area_og = (double)((At.x * (Bt.y - Ct.y)) + (Bt.x * (Ct.y - At.y)) + (Ct.x * (At.y - Bt.y))) / 2.0; 

}