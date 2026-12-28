# Havoc UI

### **Version:** 0.0.2

Havoc UI is a C++ wrapper library that aims to make Dear ImGui widgets easier to configure and compose while keeping Dear ImGui as the underlying rendering API.

## Requirements

- Coming Soon

## How to use

- Coming Soon

## Repo layout

```text
havoc-ui/
├── backend/                 # Window and ImGui/DirectX 11 setup
│   ├── Context.hpp
│   └── Window.hpp
├── components/              # Havoc UI widget headers
│   ├── button/
│   │   ├── Button.hpp
│   │   └── variants/
│   │       ├── ImageButton.hpp
│   │       └── TextButton.hpp
│   ├── font/
│   ├── image/
│   ├── progressBar/
│   ├── rectangle/
│   └── text/
├── imgui/                   # Dear ImGui source and license
├── test/                    # Tests
├── global.hpp               # Shared types, defaults, and DirectX state
├── havocUI.hpp              # Umbrella include for the library
└── README.md
```

## License and attribution

Havoc UI and Dear ImGui have separate licensing terms. Dear ImGui is included under the license in [`imgui/LICENSE.txt`](imgui/LICENSE.txt).