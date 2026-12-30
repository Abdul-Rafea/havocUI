#pragma once

#include <vector>
#include <string>

#include "../../imgui/imgui.h"

namespace havocUI {
    // Loads a font into the active ImGui atlas; construct it after havocUI::run starts.
    class Font {
    private:
        ImFont* font = nullptr;
    
        bool loadFont(const std::string& fontPath, float sizePx) {
            ImGuiIO& io = ImGui::GetIO();

            font = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), sizePx);
            return font != nullptr;
        }

    public:
        Font(const std::string& fontPath, float sizePx = 10.0f) {
            loadFont(fontPath, sizePx);
        }

        ImFont* get() const {
            return font;
        }
    };
}
