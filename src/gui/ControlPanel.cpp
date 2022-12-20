#include <gui/ControlPanel.hpp>
#include <gui/Debugger.hpp>
#include <App.hpp>

#include <imgui.h>
#include <loguru.hpp>
#include <fmt/format.h>

void EmuGUI::ControlPanel(App& app)
{
    static bool showFps = false;
    static bool showCycleTime = false;
    static bool showStyleEditor = false;
    static bool showDemoWindow = false;
    static bool showConsole = false;

    const auto name = fmt::format("{} {} - Dev Control Panel", AppInfo::appName, AppInfo::version);
    ImGui::Begin(name.c_str());
    ImGui::Text("GUI Dev");
    ImGui::Checkbox("ImGui Demo Window", &showDemoWindow); // Edit bools storing our window open/close state
    if (ImGui::Button("Style Editor")) {
        showStyleEditor = true;
    }
    ImGui::ColorEdit3("Background Color", (float*)&app.clearColor); // Edit 3 floats representing a color
    ImGui::Separator();
    ImGui::Text("Emulator");
    if (ImGui::Button("Reset")) {
        // TODO: catch errors
        ImGui::OpenPopup("Not Implemented");
    }
    ImGui::SameLine();
    if (ImGui::Button("Debug")) {
        if (app.nes.init()) {
            app.isRunning = true;
            app.showingDebugger = true;
        } else {
            ImGui::OpenPopup("ROM error");
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Start without Debugging")) {
        // TODO: impl
        ImGui::OpenPopup("Not Implemented");
        LOG_F(ERROR, "Unimplimented function invoked");
    }
    ImGui::Separator();
    ImGui::Text("Telemetry");
    ImGui::Checkbox("Show FPS", &showFps);
    ImGui::Checkbox("Show avg. cycle time", &showCycleTime);
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
    ImGui::Separator();
    ImGui::Text("General");
    ImGui::Checkbox("Show Console", &showConsole);
    ImGui::TextDisabled("More coming soon...");

    // Child Windows
    if (app.showingDebugger)
        EmuGUI::Debugger(app);

    if (showDemoWindow)
        ImGui::ShowDemoWindow(&showDemoWindow);

    if (showConsole)
        app.imguiConsole.Draw("Console", &showConsole);

    if (showStyleEditor) {
        ImGui::Begin("ImGui Style Editor", &showStyleEditor);
        ImGui::ShowStyleEditor();
        ImGui::End();
    }

    if (ImGui::BeginPopupModal("Not Implemented")) {
        ImGui::Text("Unimplemented");
        ImGui::Separator();
        if (ImGui::Button("OK", ImVec2(120, 0)))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopupModal("ROM error")) {
        ImGui::Text("Please load a ROM first.");
        ImGui::Separator();
        if (ImGui::Button("OK", ImVec2(120, 0)))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    ImGui::End();
}