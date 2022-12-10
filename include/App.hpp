#pragma once
#include "NES.hpp"
#include <imgui.h>
#include "imgui/Console.hpp"

struct App
{
    // app objects
    EmuGUI::Console imguiConsole;
    NES nes;

    // configuration variables
    ImVec4 clear_color = ImVec4(0.286f, 0.706f, 0.569f, 1.00f);

    // gui status
    bool showingDebugger = false;

    // app status
    bool running = false;
    bool paused = true;
    bool step = false;

};
