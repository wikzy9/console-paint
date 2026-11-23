cmake_minimum_required(VERSION 3.10)
project(AsciiPaint LANGUAGES CXX)

add_executable(ascii_paint
    src/main.cpp
    src/canvas.cpp
    src/drawing.cpp
    src/console.cpp
)

target_include_directories(ascii_paint PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
set_target_properties(ascii_paint PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

# Let builds from portable MinGW toolchains run without their bin directory.
if(MINGW)
    target_link_libraries(ascii_paint PRIVATE -static)
endif()
