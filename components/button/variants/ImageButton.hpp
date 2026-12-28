#pragma once

#include "../Button.hpp"
#include "../../image/Image.hpp"

namespace havocUI {
    class PngButton {
    public:
        Image image;
        Button button;
        Padding padding = {0.0f, 0.0f, 0.0f, 0.0f};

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
            image.draw();
            button.draw();
        }
    };
}
