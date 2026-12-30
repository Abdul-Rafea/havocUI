#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <string>

#include "imgui/imgui.h"

namespace havocUI {
    // Shared widget color type.
    using Color = ImVec4;

    // Widget layout values are expressed in pixels.
    struct Size {
        float width;
        float height;
    };

    struct Coords {
        float x;
        float y;
    };

    struct Bounds {
        float width;
        float height;
        float x;
        float y;
    };

    struct Padding {
        float left;    
        float right;
        float top;
        float bottom;
    };

    // Defaults keep components usable before callers customize their appearance.
    const Size DEFAULT_SIZE = {0.0f, 0.0f};
    const Coords DEFAULT_COORDS = {0.0f, 0.0f};
    const Bounds DEFAULT_BOUNDS = {0.0f, 0.0f, 0.0f, 0.0f,};
    const ImVec4 DEFAULT_COLOR = {0.0f, 0.0f, 0.0f, 1.0f};
    const std::string DEFAULT_TEXT = "text";

    // One active Context owns these shared DirectX resources at a time.
    inline Microsoft::WRL::ComPtr<ID3D11Device> g_device;
    inline Microsoft::WRL::ComPtr<ID3D11DeviceContext> g_context;
    inline Microsoft::WRL::ComPtr<IDXGISwapChain> g_swapChain;
    inline Microsoft::WRL::ComPtr<ID3D11RenderTargetView> g_rtv;
}
