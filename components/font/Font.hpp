#pragma once

#include <vector>
#include <string>

#include "../../imgui/imgui.h"

namespace havocUI {
    class Font {
    private:
    ImFont* font;
    
    bool loadFont(const std::string& fontPath, float sizePx = 10.0f) {
        ImGuiIO& io = ImGui::GetIO();

        ImFont* font = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), sizePx);
        if (font == nullptr) {
            return false;
        }

        return true;
    }

    public:
        Font(const std::string& fontPath, float sizePx = 10.0f) {
            loadFont(fontPath, sizePx);
        }

        ImFont* get() {
            return font;
        }
    };
}
