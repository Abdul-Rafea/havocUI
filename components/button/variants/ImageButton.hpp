#pragma once

#include "../Button.hpp"
#include "../../image/Image.hpp"

namespace havocUI {
    // Combines a WIC-loaded image with a Button hit target.
    class PngButton {
    public:
        Image image;
        Button button;
        Padding padding = {0.0f, 0.0f, 0.0f, 0.0f};

        PngButton(const std::wstring& filePath) : image(filePath) {}

        // Methods
        void setBounds(const Bounds& bounds) {
            image.setBounds(bounds);
            
            // Center button on image
            button.setBounds({
                bounds.width + padding.left + padding.right,
                bounds.height + padding.top + padding.bottom,
                bounds.x - padding.left,
                bounds.y - padding.top,
            });
        }

        void draw() {
            // Draw the hit target first, then paint the image over it.
            button.draw();
            image.draw();
        }
    };
}
