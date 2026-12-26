
#ifndef REQFUNCS_H
#define REQFUNCS_H

#include "picture.h"
#include "my_colours.h"
#include "helper.h"

void line(Picture &img, Position start, Position end, colour col);
void rectangle(Picture &img, Position start, Position end, colour col);
void triangle(Picture &img, Position A, Position B, Position C, colour col);
void Fill(Picture &img, Position At, Position Bt, Position Ct, colour col);
void circle(Picture &img, Position start, Position end, colour col);

#endif