#include "drawing.h"

#include <algorithm>
#include <cstdlib>
#include <queue>

namespace paint {

void drawLine(Canvas& canvas, Point start, Point end, char symbol) {
    // A fixed traversal direction makes ties independent of argument order.
    if (start.x > end.x || (start.x == end.x && start.y > end.y)) {
        std::swap(start, end);
    }

    const int dx = end.x - start.x;
    const int dy = -std::abs(end.y - start.y);
    const int stepY = start.y < end.y ? 1 : -1;
    int error = dx + dy;

    for (Point current = start;;) {
        canvas.set(current, symbol);
        if (current.x == end.x && current.y == end.y) {
            break;
        }

        const int doubledError = 2 * error;
        if (doubledError >= dy) {
            error += dy;
            ++current.x;
        }
        if (doubledError <= dx) {
            error += dx;
            current.y += stepY;
        }
    }
}

void drawRectangle(Canvas& canvas, Point first, Point second, char symbol) {
    const Point topRight{second.x, first.y};
    const Point bottomLeft{first.x, second.y};
    drawLine(canvas, first, topRight, symbol);
    drawLine(canvas, topRight, second, symbol);
    drawLine(canvas, second, bottomLeft, symbol);
    drawLine(canvas, bottomLeft, first, symbol);
}

void floodFill(Canvas& canvas, Point start, char symbol) {
    const char original = canvas.at(start);
    if (original == symbol) {
        return;
    }

    const Point offsets[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    std::queue<Point> pending;
    canvas.set(start, symbol);
    pending.push(start);

    while (!pending.empty()) {
        const Point current = pending.front();
        pending.pop();
        for (const Point offset : offsets) {
            const Point next{current.x + offset.x, current.y + offset.y};
            if (canvas.contains(next) && canvas.at(next) == original) {
                canvas.set(next, symbol);
                pending.push(next);
            }
        }
    }
}

} // namespace paint
