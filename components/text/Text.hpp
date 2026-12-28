#pragma once

#include <string>

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    class Text {
    private:
        Coords coords = DEFAULT_COORDS;

    public:
        std::string text = DEFAULT_TEXT;
        Color color = DEFAULT_COLOR;
        ImFont* font; // deafult value to be decided

        // Methods
        void setCoords(const Coords& coords) {
            this->coords = coords;
        }

        void draw() {
            using namespace ImGui;

            SetCursorPos(ImVec2(coords.x, coords.y));
            PushStyleColor(ImGuiCol_Text, color);
            PushFont(font);

            TextUnformatted(text.c_str());

            PopFont();
            PopStyleColor();
        }
    };
}