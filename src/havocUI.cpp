#include "havocUI"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    // Give ImGui first chance to consume input while preserving normal Win32 behavior.
    if (ImGui_ImplWin32_WndProcHandler(hwnd, message, wParam, lParam)) return TRUE;

    switch (message) {
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

int havocUI::run(const std::wstring& windowName, const std::function<void()>& drawUI) {
    // Establish WIC's COM requirements before creating the window or any images.
    havocUI::ComScope com;
    if (!com.isReady()) {
        MessageBoxW(nullptr, L"Could not initialize COM for Windows Imaging Component.", L"Havoc UI", MB_ICONERROR);
        return 1;
    }

    const HINSTANCE hInstance = GetModuleHandleW(nullptr);
    const std::wstring className = L"HavocUI.Window." + std::to_wstring(GetCurrentProcessId());
    Window window(WindowProc, hInstance, className, windowName);
    if (!window.hwnd) {
        MessageBoxW(nullptr, L"Could not create the Havoc UI window.", L"Havoc UI", MB_ICONERROR);
        return 1;
    }

    Context context(window.hwnd);
    if (!context.isValid()) {
        MessageBoxW(window.hwnd, L"Could not initialize Direct3D 11 or ImGui.", L"Havoc UI", MB_ICONERROR);
        DestroyWindow(window.hwnd);
        return 1;
    }

    // Process native messages, then ask the caller to draw one ImGui frame.
    MSG message = {};
    bool running = true;
    while (running) {
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (!running) break;

        context.begin();
        if (drawUI) drawUI();
        context.end();
    }

    return static_cast<int>(message.wParam);
}
