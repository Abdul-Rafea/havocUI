#pragma once

#include "../../button/Button.hpp"
#include "../../text/Text.hpp"

namespace havocUI {
    // Combines Text and Button; padding expands the hit target around the text.
    class TextButton {
    public:
        Text text;
        Button button;
        Padding padding = {};

        // Methods
        void setBounds(const Bounds& bounds) {
            text.setCoords({bounds.x, bounds.y});
            
            // Center button on text 
            button.setBounds({
                bounds.width + padding.left + padding.right,
                bounds.height + padding.top + padding.bottom,
                bounds.x - padding.left,
                bounds.y - padding.top
            });
        }

        void draw() {
            // Draw the background first so the label remains visible on top.
            button.draw();
            text.draw();
        }
    };
}
