#pragma once

#include "canvas.h"

namespace paint {

void drawLine(Canvas& canvas, Point start, Point end, char symbol);
void drawRectangle(Canvas& canvas, Point first, Point second, char symbol);
void floodFill(Canvas& canvas, Point start, char symbol);

} // namespace paint
