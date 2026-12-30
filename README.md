<img src="assets/havocUI-logo.png" alt="Logo" width="100">

# Havoc UI

### **Version:** 0.1.0

Havoc UI is a C++ library that aims to make UI easier to configure and compose.

## Included libraries and platform services

- **Dear ImGui** — immediate-mode UI primitives used to draw and interact with components.
- **Win32** — creates the native application window and delivers its input and close events.
- **Direct3D 11** — renders ImGui and component output in the window.
- **WIC** — decodes image files for the `Image` and `ImageButton` components.

## Havoc UI components:

- **Button** (`components/button/Button.hpp`) — a styled clickable button with an optional click callback.
- **TextButton** (`components/button/variants/TextButton.hpp`) — a button combined with a text label.
- **ImageButton** (`components/button/variants/ImageButton.hpp`) — a button combined with an image.
- **Image** (`components/image/Image.hpp`) — loads and draws an image using WIC and a Direct3D texture.
- **Text** (`components/text/Text.hpp`) — draws styled text.
- **Font** (`components/font/Font.hpp`) — loads and applies fonts for text rendering.
- **Rectangle** (`components/rectangle/Rectangle.hpp`) — draws a filled rectangle.
- **ProgressBar** (`components/progressBar/progressBar.hpp`) — draws a progress indicator.

## How to use

- Download the "havocUI.hpp" from the dist/ folder
- Add the folder containing "havocUI.hpp" to your compiler's include paths
- Example: -
```cpp
#define HAVOCUI_IMPLEMENTATION
#include <havocUI.hpp>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    // Your code here
    // See test/ for a component usage example.
}
```

Define `HAVOCUI_IMPLEMENTATION` in exactly one source file in your application.

## Repo layout

```text
havoc-ui/
├── assets/                  # logo
├── backend/                 # Win32 window, COM, ImGui, and Direct3D 11 setup
├── components/              # Reusable buttons, images, text, shapes, and progress bar
├── dist/
│   └── havocUI.hpp          # Generated single-header distribution
├── imgui/                   # Dear ImGui source and Win32/Direct3D 11 backends
├── src/                     # Havoc UI runtime implementation, including run()
├── test/                    # Sample application used to build and exercise the library
├── tools/                   # CMake script that combines modular sources into one header
├── CMakeLists.txt           # Maintainer build and single-header generation targets
├── global.hpp               # Shared types, defaults, and Direct3D resource declarations
├── havocUI                  # Public umbrella include used as amalgamation input
└── README.md
```

## License and attribution

Havoc UI and Dear ImGui have separate licensing terms. Dear ImGui is included under the license in [`imgui/LICENSE.txt`](imgui/LICENSE.txt).