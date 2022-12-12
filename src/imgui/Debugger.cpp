#include <imgui/Debugger.hpp>
#include <imgui/RegisterViewWindow.hpp>

void EmuGUI::Debugger(App& app)
{
    static bool showMemoryView = false;
    static bool showRegisters = false;
    static bool showDisassembly = false;

    ImGui::Begin("Debugger", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    if (app.paused)
    {
        if (ImGui::Button("Resume"))
            app.paused = false;
    }
    else
    {
        if (ImGui::Button("Pause"))
            app.paused = true;
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(!(app.paused));
    if (ImGui::Button("Step"))
    {
        app.step = true;
        app.nes.debugger.sPush8(0xaa);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (ImGui::Button("Skip"))
    {
        // app.nes.debugger.PC() = app.nes.debugger.nexPC();

        app.nes.debugger.sPush8(0xff);
        app.step = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("test"))
    {
        // app.nes.debugger.PC() = app.nes.debugger.nexPC();

        app.nes.debugger.sPop8();
        app.step = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Stop"))
    {
        app.paused = true;
        app.running = false;
        app.showingDebugger = false;
    }
    // TODO: stop and show status
    if (ImGui::CollapsingHeader("Tools"))
    {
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