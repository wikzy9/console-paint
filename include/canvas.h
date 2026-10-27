#pragma once

#include <iosfwd>
#include <string>
#include <vector>

namespace paint {

struct Point {
    int x;
    int y;
};

class Canvas {
public:
    static constexpr int maxWidth = 120;
    static constexpr int maxHeight = 60;
    static constexpr char background = '.';

    Canvas(int width, int height);

    bool contains(Point point) const;
    char at(Point point) const;
    void set(Point point, char symbol);
    void clear();
    void print(std::ostream& output) const;

private:
    std::vector<std::string> rows_;
};

} // namespace paint
