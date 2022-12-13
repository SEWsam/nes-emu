#include <gui/Debugger.hpp>
#include <gui/RegisterViewWindow.hpp>

#include <imgui.h>

void EmuGUI::Debugger(App& app)
{
    static bool showMemoryView = false;
    static bool showRegisters = false;
    static bool showDisassembly = false;

    ImGui::Begin("Debugger", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    if (app.isPaused) {
        if (ImGui::Button("Resume"))
            app.isPaused = false;
    } else {
        if (ImGui::Button("Pause"))
            app.isPaused = true;
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(!(app.isPaused));
    if (ImGui::Button("Step")) {
        app.stepPending = true;
        app.nes.debugger.sPush8(0xaa);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Skip")) {
        // app.nes.debugger.PC() = app.nes.debugger.nexPC();

        app.nes.debugger.sPush8(0xff);
        app.stepPending = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("test")) {
        // app.nes.debugger.PC() = app.nes.debugger.nexPC();

        app.nes.debugger.sPop8();
        app.stepPending = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Stop")) {
        app.isPaused = true;
        app.isRunning = false;
        app.showingDebugger = false;
    }
    // TODO: stop and show status
    if (ImGui::CollapsingHeader("Tools")) {
        ImGui::Checkbox("Show Memory View", &showMemoryView);
        ImGui::Checkbox("Show Registers", &showRegisters);
        ImGui::Checkbox("Show Disassembly", &showDisassembly);
    }

    // Child Debugger Windows
    // if (showMemoryView)
    //     MemoryViewWindow(app, &showMemoryView);

    if (showRegisters)
        RegisterViewWindow(app, &showRegisters);

    // if (showDisassembly)
    //     DisassemblyWindow(app, &showDisassembly);

    ImGui::End();
}