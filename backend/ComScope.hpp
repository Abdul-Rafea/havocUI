// ================================================================================================
// Initializes COM for the current thread and balances successful initialization.
// ================================================================================================
#pragma once

#include <objbase.h>

namespace havocUI {
    class ComScope {
    private:
        HRESULT result;

    public:
        // WIC uses COM; a changed apartment mode means COM is already initialized on this thread.
        ComScope() : result(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}

        ~ComScope() {
            if (SUCCEEDED(result)) CoUninitialize();
        }

        ComScope(const ComScope&) = delete;
        ComScope& operator=(const ComScope&) = delete;

        bool isReady() const {
            return SUCCEEDED(result) || result == RPC_E_CHANGED_MODE;
        }
    };
}
