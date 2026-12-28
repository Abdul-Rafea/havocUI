#pragma once

#include <functional>

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    class Button {
    private:
        Bounds bounds = DEFAULT_BOUNDS;

    public:
        Color backgroundColor = DEFAULT_COLOR;
        Color hoverColor = DEFAULT_COLOR;
        Color clickColor = DEFAULT_COLOR;
        float rounding = 0.0f;
        std::function<void()> onClick;

        // Methods
        void setBounds(const Bounds& bounds) {
            this->bounds = bounds;
        }

        void draw() {
            using namespace ImGui;
            
            SetCursorPos(ImVec2(bounds.x, bounds.y));
            
            PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
            PushStyleColor(ImGuiCol_Button, backgroundColor);
            PushStyleColor(ImGuiCol_ButtonHovered, hoverColor);
            PushStyleColor(ImGuiCol_ButtonActive, clickColor);

            // Draw button and handle click
            bool button = ImGui::Button("##button", ImVec2(bounds.width, bounds.height));
            if (button && onClick) {
                onClick();
            }
            
            PopStyleColor(3);
            PopStyleVar();
        }   
    };
}