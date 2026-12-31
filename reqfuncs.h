
#ifndef REQFUNCS_H
#define REQFUNCS_H

#include "picture.h"
#include "my_colours.h"
#include "helper.h"

void line(Picture &img, Position start, Position end, colour col);
void rectangle(Picture &img, Position start, Position end, colour col);
void triangle(Picture &img, Position A, Position B, Position C, colour col);

void circle(Picture &img, Position start, Position end, colour col);
void arc(Picture &img, Position start, Position end, Position Ct, colour col);

void tint(Picture &img, int tintmode);
void red(Picture &img);
void grey(Picture &img);
int read_number();
void shape(Picture &img, colour col);
void mirror(Picture &img);

#endif