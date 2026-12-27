#pragma once

#include <algorithm>

#include "../../imgui/imgui.h"
#include "../global.hpp"

class ProgressBar {
private:
    Bounds bounds = DEFAULT_BOUNDS;

public:
    ImVec4 backgroundColor = DEFAULT_COLOR;
    ImVec4 progressColor = DEFAULT_COLOR;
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
            std::clamp(progress / duration, 0.0f, 1.0f),
            ImVec2(bounds.width, bounds.height),
            ""
        );

        PopStyleColor(2);
        PopStyleVar();
    }
};