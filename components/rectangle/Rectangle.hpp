#pragma once

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    // Draws a filled rectangle relative to the current ImGui host window.
    class Rectangle {
    private:
        Bounds bounds = DEFAULT_BOUNDS;

    public:
        Color color = DEFAULT_COLOR;
        float rounding = 0.0f;

        // Methods
        void setBounds(const Bounds& bounds) {
            this->bounds = bounds;
        }

        void draw() {
            using namespace ImGui;

            ImDrawList* drawList = GetWindowDrawList();
            const ImVec2 windowPos = GetWindowPos();

            drawList->AddRectFilled(
                ImVec2(windowPos.x + bounds.x, windowPos.y + bounds.y),
                ImVec2(windowPos.x + bounds.x + bounds.width, windowPos.y + bounds.y + bounds.height),
                ColorConvertFloat4ToU32(color),
                rounding,
                ImDrawFlags_RoundCornersAll
            );
        }
    };
}
