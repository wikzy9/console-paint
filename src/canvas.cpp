#include "canvas.h"

#include <algorithm>
#include <ostream>
#include <stdexcept>

namespace paint {

Canvas::Canvas(int width, int height) {
    if (width < 1 || width > maxWidth || height < 1 || height > maxHeight) {
        throw std::invalid_argument("Invalid canvas size");
    }

    rows_.assign(height, std::string(width, background));
}

bool Canvas::contains(Point point) const {
    return point.x >= 0 && point.y >= 0
        && point.y < static_cast<int>(rows_.size())
        && point.x < static_cast<int>(rows_.front().size());
}

char Canvas::at(Point point) const {
    return rows_.at(point.y).at(point.x);
}

void Canvas::set(Point point, char symbol) {
    rows_.at(point.y).at(point.x) = symbol;
}

void Canvas::clear() {
    for (auto& row : rows_) {
        std::fill(row.begin(), row.end(), background);
    }
}

void Canvas::print(std::ostream& output) const {
    for (const auto& row : rows_) {
        output << row << '\n';
    }
}

} // namespace paint
