#pragma once

#include <windows.h>
#include <string>

#include "../global.hpp"

namespace havocUI {
    class Window {
    public:
        HINSTANCE hInstance;
        std::wstring className;
        HWND hwnd;
        float width;
        float height;
        
        Window(WNDPROC windowProc, HINSTANCE hInstance, const std::wstring& className, const std::wstring& windowName) {
            // Register the callback that receives input and close messages.
            WNDCLASSEXW wc = {};
                wc.cbSize = sizeof(WNDCLASSEXW);
                wc.style = CS_CLASSDC;
                wc.lpfnWndProc = windowProc;
                wc.hInstance = hInstance;
                wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(static_cast<ULONG_PTR>(32512)));
                wc.lpszClassName = className.c_str();

                RegisterClassExW(&wc);

            // Create a standard window so the user can resize or close the app.
            hwnd = CreateWindowExW(
                0,
                className.c_str(),
                windowName.c_str(),
                WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720,
                nullptr, nullptr, hInstance, nullptr
            );

            // Store client dimensions, excluding the title bar and window borders.
            RECT clientRect = {};
            if (hwnd && GetClientRect(hwnd, &clientRect)) {
                width = static_cast<float>(clientRect.right - clientRect.left);
                height = static_cast<float>(clientRect.bottom - clientRect.top);
            } else {
                width = 0.0f;
                height = 0.0f;
            }

            // Set variables
            this->hInstance = hInstance;
            this->className = className;
        }

        ~Window() {
            UnregisterClassW(className.c_str(), hInstance);
        }
    };
}