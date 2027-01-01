//Jayyhan Suleman BSCS26002

#ifndef MYFUNCS_H
#define MYFUNCS_H

#include "picture.h"
#include "my_colours.h"
#include "helper.h"

inline int g = 1, b = 2, r = 0;

struct coord {
    int x;
    int y;
};

struct shape_STR {
    char shape; // letter identifier of shape
    coord pos; //current position of shape
    colour shape_col; //shape colour
    int bot_points; //how many bottom points?
    coord bot_pos[4] = {}; //positions of bottom points
    int width; // x-wise length
    int depth; // y-wise length
    coord All_pos[4] = {}; //positions of all points
};

bool drawToPicture(const char filename[], Picture &img);

void drawHorizontalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);
void drawVerticalLine (Picture &img, int posX, int posY, int length, int thickness, colour col);

void drawNumbers(Picture &img, int posX, int posY, int fontsize, colour col, int num);
void drawMultiNumbersChar(Picture &img, int posX, int posY, int fontsize, colour col, char value[100]);
void drawMultiNumbersInt(Picture &img, int posX, int posY, int fontsize, colour col, int score);

void colourPicker(Picture &img);
void Fill(Picture &img, Position At, Position Bt, Position Ct, colour col);

char RelationToLine(Position P, Position La, Position Lb); //Up = Left = L ... Down = Right = R

void myline(Picture &img, Position start, Position end, colour col);
void myrectangle(Picture &img, Position start, Position end, colour col);

void tintgreen(Picture &img);
void tintblue(Picture &img);
#endif