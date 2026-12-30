#pragma once

#include <windows.h>
#include <d3d11.h>
#include <wincodec.h>
#include <wrl/client.h>

#include <vector>
#include <string>

#include "../../imgui/imgui.h"
#include "../../global.hpp"

namespace havocUI {
    // Loads a file through WIC and uploads its pixels as a DirectX texture.
    class Image {
    private:
        Bounds bounds = {100.0f, 100.0f, 0.0f, 0.0f};
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> image;


        bool loadImageTexture(const wchar_t* filePath) {
            using Microsoft::WRL::ComPtr;

            // Image textures can only be created after the framework has a D3D device.
            if (!g_device) return false;

            ComPtr<IWICImagingFactory> wic;
            if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))))
                return false;

            ComPtr<IWICBitmapDecoder> decoder;
            if (FAILED(wic->CreateDecoderFromFilename(filePath, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)))
                return false;

            ComPtr<IWICBitmapFrameDecode> frame;
            if (FAILED(decoder->GetFrame(0, &frame)))
                return false;

            UINT width = 0, height = 0;
            if (FAILED(frame->GetSize(&width, &height)) || width == 0 || height == 0)
                return false;

            ComPtr<IWICFormatConverter> converter;
            if (FAILED(wic->CreateFormatConverter(&converter)))
                return false;

            if (FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA,
                WICBitmapDitherTypeNone, nullptr, 0.0f, WICBitmapPaletteTypeMedianCut)))
                return false;

            const UINT stride = width * 4;
            std::vector<BYTE> rgba(static_cast<size_t>(height) * stride);
            if (FAILED(converter->CopyPixels(nullptr, stride, static_cast<UINT>(rgba.size()), rgba.data())))
                return false;

            D3D11_TEXTURE2D_DESC desc = {};
            desc.Width = width;
            desc.Height = height;
            desc.MipLevels = 1;
            desc.ArraySize = 1;
            desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.Usage = D3D11_USAGE_IMMUTABLE;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

            D3D11_SUBRESOURCE_DATA initData = {};
            initData.pSysMem = rgba.data();
            initData.SysMemPitch = stride;

            ComPtr<ID3D11Texture2D> tex;
            if (FAILED(g_device->CreateTexture2D(&desc, &initData, &tex)))
                return false;

            if (FAILED(g_device->CreateShaderResourceView(tex.Get(), nullptr, image.GetAddressOf())))
                return false;

            bounds.width = width;
            bounds.height = height;
            return true;
        }

    public:
        Image(const std::wstring& filePath) {
            if (!loadImageTexture(filePath.c_str())) {
                return; // error handling coming soon
            }
        }

        ~Image() {
            image.Reset();
        }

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

        bool isLoaded() const {
            return image.Get() != nullptr;
        }
    };
}