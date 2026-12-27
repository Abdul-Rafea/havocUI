#pragma once

#include <wrl/client.h>
#include <d3d11.h>

#include "../../imgui/imgui.h"
#include "../global.hpp"

class Image {
private:
    Bounds bounds = {100.0f, 100.0f, 0.0f, 0.0f};

public:
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> image;

    // Methods
    void setBounds(const Bounds& bounds) {
        this->bounds = bounds;
    }

    void draw() {
        ImGui::SetCursorPos(ImVec2(bounds.x, bounds.y));
        ImGui::Image((ImTextureID)image.Get(), ImVec2(bounds.width, bounds.height));
    }

    void release() {
        image.Reset();
    }
};