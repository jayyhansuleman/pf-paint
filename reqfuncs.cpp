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
border
frame
text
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

void tint(Picture &img, int tintmode) {
    int x = 0, y =0;
    int red, green, blue;
    int l,m,n;
    if (tintmode < 2) {
        //blue
        green = 0;
        blue = 80;
        red = 0;
    }
    if (tintmode == 2) {
        //green
        green = 80;
        blue = 0;
        red = 0;
    }
    if (tintmode > 2) {
        //red
        green = 0;
        blue = 0;
        red = 80;
    }


    while (x < img.W) {
        while (y < img.H) {
            l = img.pic[y][x][g] + green;
            m = img.pic[y][x][b] + blue;
            n = img.pic[y][x][r] + red;
            if (l > 255) l = 255;
            if (m > 255) m = 255;
            if (n > 255) n = 255;
            
            img.pic[y][x][g] = l;
            img.pic[y][x][b] = m;
            img.pic[y][x][r] = n;
            y += 1;
        }
        x += 1;
        y = 0;
    }
}

void red(Picture &img) {
    tint(img, 3);
}

void grey(Picture &img) {
    int x = 0, y =0;
    int avg;
    avg = (img.pic[y][x][g] + img.pic[y][x][b] + img.pic[y][x][r]) / 3;

    while (x < img.W) {
        while (y < img.H) {
            img.pic[y][x][g] = avg;
            img.pic[y][x][b] = avg;
            img.pic[y][x][r] = avg;
            y += 1;
        }
        x += 1;
        y = 0;
    }
}

int read_number() {
    int thenum = 0;
    while (true) {
        if (is_key_pressed('0')) thenum = (thenum *10) + 0;
        if (is_key_pressed('1')) thenum = (thenum *10) + 1;
        if (is_key_pressed('2')) thenum = (thenum *10) + 2;
        if (is_key_pressed('3')) thenum = (thenum *10) + 3;
        if (is_key_pressed('4')) thenum = (thenum *10) + 4;
        if (is_key_pressed('5')) thenum = (thenum *10) + 5;
        if (is_key_pressed('6')) thenum = (thenum *10) + 6;
        if (is_key_pressed('7')) thenum = (thenum *10) + 7;
        if (is_key_pressed('8')) thenum = (thenum *10) + 8;
        if (is_key_pressed('9')) thenum = (thenum *10) + 9;

        if(is_key_down(257)) break;
    }
    return thenum;
}

void shape(Picture &img, colour col) {
    cout << "enter how many points?\n";

    Position point[12] = {};
    int points = read_number();
    cout << "Go to position you want and press P\n";
    int i = 0;
    while (i < points) {
        if (is_key_pressed('P')) {
            point[i] = get_mouse_pos();
            i += 1;
            cout << "Drawn point " << i << " of " << points << ".\n";
        }
    }
    i = 1;
    while (i < points) {
        line(img, point[i-1], point[i], col);
        i += 1;
    }
    cout << "Made shape with " << points << " points.\n";
}

void mirror(Picture &img) {
    //VERTICAL MID LINE OF SYMMETRY ONLY
    int mid;
    int temp[3];
    int x = 0, y= 100;
    if (img.W % 2 == 0) {
        mid = img.W / 2;
    }
    else {
        mid = (img.W + 1) / 2;
    }
    x = mid + 1;

    while ((mid + x) < img.W && (mid - x) >= 0) {
        while (y < img.H) {
            temp[r] = img.pic[mid + x][y][r];
            temp[b] = img.pic[mid + x][y][b];
            temp[g] = img.pic[mid + x][y][g];

            img.pic[mid - x][y][r] = img.pic[mid + x][y][r];
            img.pic[mid - x][y][b] = img.pic[mid + x][y][b];
            img.pic[mid - x][y][g] = img.pic[mid + x][y][g];

            img.pic[mid + x][y][r] = temp[r];
            img.pic[mid + x][y][b] = temp[b];
            img.pic[mid + x][y][g] = temp[g];
            y += 1;
        }
        y = 100;
        x += 1;
    }
}

void crop(Picture &img) {
    Picture copy = img;
    cout << "Go to the max and min of crop bounding box and press A\n";
    Position points[2];
    int i = 0;
    while (i < 2) {
        if (is_key_pressed('A')) {
            points[i] = get_mouse_pos();
            i += 1;
        }
    }
    rectangle(img, points[0], points[1], my_black);
    cout << "Press ENTER to confirm bounding box. Press ESC to cancel cropping\n";
    while (true) {
        if (is_key_pressed(257)) {
            int x = 0, y = 0;
            Picture newe;
            newe.H = points[1].y - points[0].y;
            if (newe.H < 0) newe.H *= -1; 
            newe.W = points[1].x - points[0].x;
            if (newe.W < 0) newe.W *= -1;
            Position start;
            if (points[1].x >= points[0].x) start.x = points[0].x;
            else start.x = points[1].x;
            if (points[1].y >= points[0].y) start.y = points[0].y;
            else start.y = points[1].y;

            //border(img, start, end, my_black);
            x = 80;
            while (x < img.H) {
                while (y < img.W) {
                    img.pic[x][y][r] = 0;
                    img.pic[x][y][r] = 0;
                    img.pic[x][y][r] = 0;
                    y += 1;
                }
                y = 0;
                x += 1;
            }
            x = 0;
            while (x < newe.H) {
                while (y < newe.W) {
                    img.pic[start.x + x][start.y + y][r] = copy.pic[start.x + x][start.y + y][r];
                    img.pic[start.x + x][start.y + y][b] = copy.pic[start.x + x][start.y + y][b];
                    img.pic[start.x + x][start.y + y][g] = copy.pic[start.x + x][start.y + y][g];
                    y += 1;
                }
                y = 0;
                x += 1;
            }
            
            break;
        }
        if (is_key_pressed(256)) {
            img = copy;
            break;
        }
    }
}

void text(Position point) {
    cout << "Type your text. Press ENTER to end. Max 200 characters\n";
    char tee[200] = {};
    int i = 0;
    char k;
    while(i < 200) {
        if (is_key_pressed(257)) {
            break;
        }
        k = GetCharPressed();
        if (k > 31 && k < 126) {
            tee[i] = k;
            i += 1;
        }
    }
    BeginDrawing();
    DrawText(tee, point.x, point.y, 4, BLACK);
    EndDrawing();
}