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
#include <cmath>

#include <raylib.h>

using namespace std;

/*
stretch
scale
crop
circle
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
            n = (long long)((start.y - end.y)*x)+((end.x - start.x)*y) - (long long)((end.x*start.y) - (start.x*end.y));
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
    int height, length;
    height = 1 + greaters.y - lessers.y;
    length = 1 + greaters.x - lessers.x;
    drawHorizontalLine(img, lessers.x, lessers.y, length, 3, col);
    drawHorizontalLine(img, lessers.x, greaters.y, length, 3, col);
    drawVerticalLine(img, lessers.x, greaters.y, height, 3, col);
    drawVerticalLine(img, greaters.x, greaters.y, height, 3, col);
}

void triangle(Picture &img, Position At, Position Bt, Position Ct, colour col) {
    line(img, At, Bt, col);
    line(img, Ct, Bt, col);
    line(img, Ct, At, col);
}

void circle(Picture &img, Position start, Position end, colour col) {
    int y = 0;
    int x = 0;
    long long n = 0;
    int range = 300;

    int rad  = (int)(sqrt((start.x - end.x)*(start.x - end.x) + (start.y - end.y)*(start.y - end.y)) / 2);
    Position mini, maxi;
    mini.x = (start.x + end.x) / 2;
    maxi.x = mini.x;
    maxi.x += rad;
    mini.x -= rad;
    mini.y = (start.y + end.y) / 2;
    maxi.y = mini.y;
    maxi.y += rad;
    mini.y -= rad;

    x = mini.x;
    y = mini.y;

    while (x <= maxi.x) {
        while (y <= maxi.y) {
            if (x >= 0 && y >= 0 && x < img.W && y < img.H) {
                n = (long long)(x - start.x) * (x - end.x) + (long long)(y - start.y) * (y - end.y);
                if (n > -1*range && n < range) {
                    img.pic[y][x][g] =  col.g;
                    img.pic[y][x][b] =  col.b;
                    img.pic[y][x][r] =  col.r;
                }
            }
            y += 1;
        }
        y = mini.y;
        x += 1;
    }
}

void arc(Picture &img, Position start, Position end, Position Ct, colour col) {
    int y = 0;
    int x = 0;
    long long n = 0;
    int range = 300;

    bool cond;
    if (RelationToLine(Ct, start, end) == 'R') {cond = true;}
    else cond = false;

    int rad  = (int)(sqrt((start.x - end.x)*(start.x - end.x) + (start.y - end.y)*(start.y - end.y)) / 2);
    Position mini, maxi;
    mini.x = (start.x + end.x) / 2;
    maxi.x = (start.x + end.x) / 2;
    
    mini.y = (start.y + end.y) / 2;
    maxi.y = (start.y + end.y) / 2;
    if (cond) {
        maxi.x += rad / 2;
        maxi.y += rad / 2;
        
        mini.x -= rad;
        mini.y -= rad;
    }
    else {
        maxi.x += rad;
        maxi.y += rad;
        
        mini.x -= rad / 2;
        mini.y -= rad / 2;
    }

    x = mini.x;
    y = mini.y;

    while (x <= maxi.x) {
        while (y <= maxi.y) {
            if (x >= 0 && y >= 0 && x < img.W && y < img.H) {
                n = (long long)(x - start.x) * (x - end.x) + (long long)(y - start.y) * (y - end.y);
                if (n > -1*range && n < range) {
                    img.pic[y][x][g] =  col.g;
                    img.pic[y][x][b] =  col.b;
                    img.pic[y][x][r] =  col.r;
                }
            }
            y += 1;
        }
        y = mini.y;
        x += 1;
    }
}