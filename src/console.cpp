#include "console.h"

#include "canvas.h"
#include "drawing.h"

#include <charconv>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <system_error>

namespace paint {
namespace {

void printHelp(std::ostream& output) {
    output << "Commands:\n"
           << "  new WIDTH HEIGHT       Create an empty canvas (1..120 x 1..60)\n"
           << "  line X1 Y1 X2 Y2 CHAR  Draw a line\n"
           << "  rect X1 Y1 X2 Y2 CHAR  Draw a rectangle outline\n"
           << "  fill X Y CHAR          Fill a connected region\n"
           << "  show                   Print the canvas\n"
           << "  clear                  Reset the canvas\n"
           << "  help                   Show these commands\n"
           << "  exit                   Close the editor\n"
           << "Coordinates start at (0,0) in the top-left corner.\n"
           << "CHAR is one visible ASCII character. The background is '.'.\n";
}

bool readInt(std::istringstream& arguments, int& number) {
    std::string token;
    if (!(arguments >> token)) {
        return false;
    }

    const char* end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, number);
    return result.ec == std::errc{} && result.ptr == end;
}

bool readPoint(std::istringstream& arguments, Point& point) {
    return readInt(arguments, point.x) && readInt(arguments, point.y);
}

bool readSymbol(std::istringstream& arguments, char& symbol) {
    std::string token;
    if (!(arguments >> token) || token.size() != 1
        || token.front() < '!' || token.front() > '~') {
        return false;
    }
    symbol = token.front();
    return true;
}

bool atEnd(std::istringstream& arguments) {
    arguments >> std::ws;
    return arguments.eof();
}

} // namespace

void runConsole(std::istream& input, std::ostream& output) {
    Canvas canvas(24, 10);
    output << "ASCII Paint | type help for commands\n";

    std::string line;
    for (;;) {
        output << "paint> " << std::flush;
        if (!std::getline(input, line)) {
            return;
        }

        std::istringstream arguments(line);
        std::string command;
        if (!(arguments >> command)) {
            continue;
        }

        if (command == "new") {
            int width;
            int height;
            if (!readInt(arguments, width) || !readInt(arguments, height) || !atEnd(arguments)
                || width < 1 || width > Canvas::maxWidth
                || height < 1 || height > Canvas::maxHeight) {
                output << "Error: expected new WIDTH HEIGHT (1..120 x 1..60).\n";
                continue;
            }
            canvas = Canvas(width, height);
        } else if (command == "line" || command == "rect") {
            Point start;
            Point end;
            char symbol;
            if (!readPoint(arguments, start) || !readPoint(arguments, end)
                || !readSymbol(arguments, symbol) || !atEnd(arguments)) {
                output << "Error: expected " << command << " X1 Y1 X2 Y2 CHAR.\n";
                continue;
            }
            if (!canvas.contains(start) || !canvas.contains(end)) {
                output << "Error: coordinates are outside the canvas.\n";
                continue;
            }
            if (command == "line") {
                drawLine(canvas, start, end, symbol);
            } else {
                drawRectangle(canvas, start, end, symbol);
            }
        } else if (command == "fill") {
            Point start;
            char symbol;
            if (!readPoint(arguments, start) || !readSymbol(arguments, symbol)
                || !atEnd(arguments)) {
                output << "Error: expected fill X Y CHAR.\n";
                continue;
            }
            if (!canvas.contains(start)) {
                output << "Error: coordinates are outside the canvas.\n";
                continue;
            }
            floodFill(canvas, start, symbol);
        } else if (command == "show" || command == "clear"
                   || command == "help" || command == "exit") {
            if (!atEnd(arguments)) {
                output << "Error: " << command << " takes no arguments.\n";
                continue;
            }
            if (command == "exit") {
                return;
            }
            if (command == "help") {
                printHelp(output);
                continue;
            }
            if (command == "clear") {
                canvas.clear();
            }
        } else {
            output << "Error: unknown command. Type help.\n";
            continue;
        }

        canvas.print(output);
    }
}

} // namespace paint
