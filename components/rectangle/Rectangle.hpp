#pragma once

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    class Rectangle {
    private:
        Bounds bounds = DEFAULT_BOUNDS;

    public:
        Color color = DEFAULT_COLOR;
        float rounding = 0.0f;

        // Methods
        void draw() {
            using namespace ImGui;

            ImDrawList* drawList = GetWindowDrawList();

            drawList->AddRectFilled(
                ImVec2(bounds.x, bounds.y),
                ImVec2(bounds.x + bounds.width, bounds.y + bounds.height),
                ColorConvertFloat4ToU32(color),
                rounding,
                ImDrawFlags_RoundCornersAll
            );
        }
    };
}
