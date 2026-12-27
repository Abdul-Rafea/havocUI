#pragma once

#include <string>

#include "../imgui/imgui.h"

// Structs
struct Size {
    float width;
    float height;
};

struct Coords {
    float x;
    float y;
};

struct Bounds {
    float width;
    float height;
    float x;
    float y;
};

struct Padding {
    float left;    
    float right;
    float top;
    float bottom;
};

// Default values
const Size DEFAULT_SIZE = {0.0f, 0.0f};
const Coords DEFAULT_COORDS = {0.0f, 0.0f};
const Bounds DEFAULT_BOUNDS = {0.0f, 0.0f, 0.0f, 0.0f,};
const ImVec4 DEFAULT_COLOR = {0.0f, 0.0f, 0.0f, 1.0f};
const std::string DEFAULT_TEXT = "text";