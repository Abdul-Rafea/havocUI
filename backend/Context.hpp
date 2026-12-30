// ================================================================================================
// Coordinates ImGui and DirectX11 frame generation and destruction order
// ================================================================================================
#pragma once

#include "DirectX11Context.hpp"
#include "ImGuiContext.hpp"

namespace havocUI {
    class Context {
    private:
        // Declare DirectX first so ImGui shuts down before the device is released.
        DirectX11Context directX;
        ImGuiContext imgui;

    public:
        explicit Context(HWND hwnd) :
            directX(hwnd), imgui(hwnd, directX.isValid()) {}

        bool isValid() const {
            return directX.isValid() && imgui.isValid();
        }

        void begin() {
            if (!isValid()) return;

            // Target must be ready before ImGui begins building the frame.
            directX.beginFrame();
            imgui.beginFrame();
        }

        void end() {
            if (!isValid()) return;

            // Render ImGui into the target, then display that target.
            imgui.renderFrame();
            directX.present();
        }
    };
}
