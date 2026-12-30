// ================================================================================================
// Connects ImGui to the native window and DirectX renderer.
// ================================================================================================
#pragma once

#include <windows.h>

#include "../imgui/imgui.h"
#include "../imgui/backends/imgui_impl_win32.h"
#include "../imgui/backends/imgui_impl_dx11.h"

namespace havocUI {
    class ImGuiContext {
    private:
        bool isInitialized = false;

        void init(HWND hwnd) {
            // DirectX context must already be valid before the renderer backend starts.
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
            io.IniFilename = nullptr;
            ImGui::StyleColorsDark();

            if (!ImGui_ImplWin32_Init(hwnd)) {
                ImGui::DestroyContext();
                return;
            }

            if (!ImGui_ImplDX11_Init(g_device.Get(), g_context.Get())) {
                ImGui_ImplWin32_Shutdown();
                ImGui::DestroyContext();
                return;
            }

            isInitialized = true;
        }

    public:
        ImGuiContext(HWND hwnd, bool isDirectX11Ready) {
            if (isDirectX11Ready) init(hwnd);
        }

        ~ImGuiContext() {
            if (!isInitialized) return;

            ImGui_ImplDX11_Shutdown();
            ImGui_ImplWin32_Shutdown();
            ImGui::DestroyContext();
        }

        bool isValid() const {
            return isInitialized;
        }

        void beginFrame() {
            if (!isInitialized) return;

            // Poll both platform/renderer backends, then open the full-window component host.
            ImGui_ImplDX11_NewFrame();
            ImGui_ImplWin32_NewFrame();
            ImGui::NewFrame();

            const ImGuiViewport* viewport = ImGui::GetMainViewport();
            ImGui::SetNextWindowPos(viewport->Pos);
            ImGui::SetNextWindowSize(viewport->Size);

            const ImGuiWindowFlags hostFlags =
                ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBackground;
            ImGui::Begin("##SplashHost", nullptr, hostFlags);
        }

        void renderFrame() {
            if (!isInitialized) return;

            // Convert the component draw calls into data for the DirectX backend.
            ImGui::End();
            ImGui::Render();
            ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        }
    };
}
