#pragma once

#include <windows.h>

#include "../imgui/imgui.h"
#include "../imgui/backends/imgui_impl_win32.h"
#include "../imgui/backends/imgui_impl_dx11.h"
#include "../global.hpp"

namespace havocUI {
    class Context {
    private:
        void initImgui(HWND hwnd) {
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
            io.IniFilename = nullptr; // Don't write imgui.ini to disk

            ImGui::StyleColorsDark();

            ImGui_ImplWin32_Init(hwnd);
            ImGui_ImplDX11_Init(g_device.Get(), g_context.Get());
        }
        
        bool initDirectX11(HWND hwnd) {
            DXGI_SWAP_CHAIN_DESC sd = {};
            sd.BufferCount = 2;
            sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            sd.BufferDesc.RefreshRate.Numerator = 60;
            sd.BufferDesc.RefreshRate.Denominator = 1;
            sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            sd.OutputWindow = hwnd;
            sd.SampleDesc.Count = 1;
            sd.Windowed = TRUE;
            sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

            D3D_FEATURE_LEVEL featureLevel;
            const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0 };

            HRESULT hr = D3D11CreateDeviceAndSwapChain(
                nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
                levels, 1, D3D11_SDK_VERSION, &sd,
                &g_swapChain, &g_device, &featureLevel, &g_context
            );
            if (FAILED(hr)) return false;

            // Create render taget
            if (!g_swapChain || !g_device) return;
            Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
            if (SUCCEEDED(g_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)))) {
                g_device->CreateRenderTargetView(backBuffer.Get(), nullptr, &g_rtv);
            }
            
            return true;
        }

    public:
        Context(HWND hwnd) {
            initDirectX11(hwnd);
            initImgui(hwnd);
        }

        ~Context() {
            // shudown Imgui
            ImGui_ImplDX11_Shutdown();
            ImGui_ImplWin32_Shutdown();
            ImGui::DestroyContext();

            // reset dirextX 11 state
            g_rtv.Reset();
            g_swapChain.Reset();
            g_context.Reset();
            g_device.Reset();
        }

        void begin() {
            // Start ImGui frame
            ImGui_ImplDX11_NewFrame();
            ImGui_ImplWin32_NewFrame();
            ImGui::NewFrame();

            // Set viewport size to fullscreen
            const ImGuiViewport* vp = ImGui::GetMainViewport();
            ImGui::SetNextWindowPos(vp->Pos);
            ImGui::SetNextWindowSize(vp->Size);

            ImGuiWindowFlags hostFlags =
                ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBackground;

            ImGui::Begin("##SplashHost", nullptr, hostFlags);
        }

        void end() {

        } 
    };
}