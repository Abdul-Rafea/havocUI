# Havoc UI

### **Version:** 0.0.1

Havoc UI is a C++ wrapper library that aims to make Dear ImGui widgets easier to configure and compose while keeping Dear ImGui as the underlying rendering API.

## Repository layout

```text
havoc-ui/
├── imgui/       # Dear ImGui source and license
├── src/         # Havoc UI wrapper headers
│   ├── button/
│   ├── image/
│   ├── text/
│   └── ...
├── test/        # Tests and integration examples
└── README.md
```

## Requirements

- to be decided

## Using the library

Add the repository root to your compiler include paths so wrapper and Dear ImGui headers can be resolved. For example:

```cpp
#include "src/global.hpp"
#include "src/button/Button.hpp"

// Call this between ImGui::NewFrame() and ImGui::Render().
Button button;
button.setBounds({200.0f, 40.0f, 20.0f, 20.0f});
button.backgroundColor = {0.2f, 0.5f, 0.8f, 1.0f};
button.onClick = []() {
    // Handle the click.
};
button.draw();
```

## License and attribution

Havoc UI and Dear ImGui have separate licensing terms. Dear ImGui is included under the license in [`imgui/LICENSE.txt`](imgui/LICENSE.txt).