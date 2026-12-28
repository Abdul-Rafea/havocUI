#pragma once

#include <windows.h>
#include <string>

namespace havocUI {
    class Window {
    public:
        HINSTANCE hInstance;
        std::wstring className;
        HWND hwnd;
        float width;
        float height;
        
        Window(WNDPROC windowProc, HINSTANCE hInstance, const std::wstring& className, const std::wstring& windowName) {
            // Create window clas
            WNDCLASSEXW wc = {};
                wc.cbSize = sizeof(WNDCLASSEXW);
                wc.style = CS_CLASSDC;
                wc.lpfnWndProc = windowProc;
                wc.hInstance = hInstance;
                wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(static_cast<ULONG_PTR>(32512)));
                wc.lpszClassName = className.c_str();

                RegisterClassExW(&wc);

            // Create handle
            hwnd = CreateWindowExW(
                0,
                className.c_str(),
                windowName.c_str(),
                WS_POPUP | WS_VISIBLE,
                CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720,
                nullptr, nullptr, hInstance, nullptr
            );

            // Get screen bounds
            RECT clientRect = {};
            width = clientRect.right - clientRect.left;
            height = clientRect.bottom - clientRect.top;

            // Set variables
            this->hInstance = hInstance;
            this->className = className;
        }

        ~Window() {
            UnregisterClassW(className.c_str(), hInstance);
        }
    };
}