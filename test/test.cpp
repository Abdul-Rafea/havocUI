#define HAVOCUI_IMPLEMENTATION
#include <havocUI.hpp>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int clicks = 0;

    havocUI::Text title;
    title.text = "Havoc UI";
    title.color = ImVec4(0.95f, 0.96f, 1.0f, 1.0f);
    title.setCoords({36.0f, 28.0f});

    havocUI::Text description;
    description.text = "The application loop and DirectX 11 setup are handled by havocUI::run.";
    description.color = ImVec4(0.72f, 0.76f, 0.83f, 1.0f);
    description.setCoords({36.0f, 72.0f});

    havocUI::Rectangle panel;
    panel.setBounds({520.0f, 164.0f, 36.0f, 120.0f});
    panel.color = ImVec4(0.12f, 0.16f, 0.23f, 1.0f);
    panel.rounding = 8.0f;

    havocUI::Button button;
    button.setBounds({180.0f, 42.0f, 56.0f, 146.0f});
    button.backgroundColor = ImVec4(0.16f, 0.32f, 0.52f, 1.0f);
    button.hoverColor = ImVec4(0.20f, 0.42f, 0.68f, 1.0f);
    button.clickColor = ImVec4(0.12f, 0.25f, 0.42f, 1.0f);
    button.onClick = [&clicks]() { ++clicks; };

    havocUI::TextButton textButton;
    textButton.text.text = "Text button";
    textButton.text.color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    textButton.padding = {12.0f, 12.0f, 5.0f, 5.0f};
    textButton.setBounds({170.0f, 38.0f, 270.0f, 148.0f});
    textButton.button.backgroundColor = ImVec4(0.25f, 0.37f, 0.28f, 1.0f);
    textButton.button.hoverColor = ImVec4(0.31f, 0.48f, 0.35f, 1.0f);
    textButton.button.clickColor = ImVec4(0.19f, 0.30f, 0.22f, 1.0f);
    textButton.button.onClick = [&clicks]() { clicks += 10; };

    havocUI::ProgressBar progress;
    progress.setBounds({360.0f, 28.0f, 56.0f, 222.0f});
    progress.backgroundColor = ImVec4(0.16f, 0.18f, 0.22f, 1.0f);
    progress.progressColor = ImVec4(0.22f, 0.64f, 0.86f, 1.0f);
    progress.duration = 20.0f;

    // The callback builds one UI frame; havocUI::run owns the native window and render loop.
    return havocUI::run(L"Havoc UI test", [&]() {
        panel.draw();
        title.draw();
        description.draw();
        button.draw();
        textButton.draw();
        progress.updateProgress(ImGui::GetIO().DeltaTime);
        progress.draw();

        ImGui::SetCursorPos(ImVec2(56.0f, 202.0f));
        ImGui::Text("Button clicks: %d", clicks);
    });
}
