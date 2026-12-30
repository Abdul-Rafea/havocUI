// ================================================================================================
// Owns the DirectX device, swap chain, and render target used by ImGui.
// ================================================================================================
#pragma once

#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include "../global.hpp"

namespace havocUI {
    class DirectX11Context {
    private:
        bool initialized = false;

        bool init(HWND hwnd) {
            // Create a hardware D3D11 device and a swap chain attached to the app window.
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

            const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0};
            D3D_FEATURE_LEVEL featureLevel = {};
            const HRESULT result = D3D11CreateDeviceAndSwapChain(
                nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
                levels, 1, D3D11_SDK_VERSION, &sd,
                &g_swapChain, &g_device, &featureLevel, &g_context
            );
            if (FAILED(result) || !g_swapChain || !g_device || !g_context) return false;

            Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
            if (FAILED(g_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)))) return false;
            if (FAILED(g_device->CreateRenderTargetView(backBuffer.Get(), nullptr, &g_rtv))) return false;

            return true;
        }

    public:
        explicit DirectX11Context(HWND hwnd) : initialized(init(hwnd)) {}

        ~DirectX11Context() {
            g_rtv.Reset();
            g_swapChain.Reset();
            g_context.Reset();
            g_device.Reset();
        }

        bool isValid() const {
            return initialized;
        }

        void beginFrame() {
            if (!initialized) return;

            // Bind and clear the render target before ImGui submits its draw data.
            ID3D11RenderTargetView* renderTarget = g_rtv.Get();
            const float clearColor[4] = {0.08f, 0.09f, 0.12f, 1.0f};
            g_context->OMSetRenderTargets(1, &renderTarget, nullptr);
            g_context->ClearRenderTargetView(renderTarget, clearColor);
        }

        void present() {
            // Present with vsync to avoid rendering faster than the display refresh rate.
            if (initialized) g_swapChain->Present(1, 0);
        }
    };
}
