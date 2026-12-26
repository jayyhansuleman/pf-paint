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
line
read_number
tint
grey
rectangle
red
*/

void line(Picture &img, Position start, Position end, colour col) {
    int y = 0;
    int x = 0;
    int n = 0;
    cout << "Coordinates: (" << start.x << ", " << start.y << "), ("  << end.x << ", " << end.y << ")\n";

    while (x < img.W) {
        while (y < img.H) {
            n = ((start.y - end.y)*x)+((end.x - start.x)*y) - ((end.x*start.y) - (start.x*end.y));
            if (n == 0) {
                img.pic[y][x][g] =  col.g;
                img.pic[y][x][b] =  col.b;
                img.pic[y][x][r] =  col.r;
                cout << "True!";
            }
            y += 1;
        }
        y = 0;
        x += 1;
    }
    cout << "Line drawn!\n";
} 