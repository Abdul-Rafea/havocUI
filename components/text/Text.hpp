#pragma once

#include <string>

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    // Draws text at local coordinates; a null font uses ImGui's current default.
    class Text {
    private:
        Coords coords = DEFAULT_COORDS;

    public:
        std::string text = DEFAULT_TEXT;
        Color color = DEFAULT_COLOR;
        ImFont* font = nullptr;

        // Methods
        void setCoords(const Coords& coords) {
            this->coords = coords;
        }

        void draw() {
            using namespace ImGui;

            SetCursorPos(ImVec2(coords.x, coords.y));
            PushStyleColor(ImGuiCol_Text, color);
            if (font) PushFont(font);

            TextUnformatted(text.c_str());

            if (font) PopFont();
            PopStyleColor();
        }
    };
}