#pragma once

#include <algorithm>

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    // Progress is measured in elapsed seconds and normalized by duration when drawn.
    class ProgressBar {
    private:
        Bounds bounds = DEFAULT_BOUNDS;
        
    public:
        Color backgroundColor = DEFAULT_COLOR;
        Color progressColor = DEFAULT_COLOR;
        float rounding = 0.0f;
        float progress = 0.0f;
        float duration = 2.0f;

        // Methods
        void setBounds(const Bounds& bounds) {
            this->bounds = bounds;
        }

        void updateProgress(float deltaTime) {
            progress += deltaTime;
        }

        void draw() {
            using namespace ImGui;
            
            SetCursorPos(ImVec2(bounds.x, bounds.y));
            
            PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
            PushStyleColor(ImGuiCol_FrameBg, backgroundColor);
            PushStyleColor(ImGuiCol_PlotHistogram, progressColor);
            
            ImGui::ProgressBar(
                duration > 0.0f ? std::clamp(progress / duration, 0.0f, 1.0f) : 0.0f,
                ImVec2(bounds.width, bounds.height),
                ""
            );

            PopStyleColor(2);
            PopStyleVar();
        }
    };
}
