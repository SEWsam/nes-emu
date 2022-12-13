#pragma once
#include "NES.hpp"
#include "gui/Console.hpp"

#include <imgui.h>

struct App {
    // app objects
    EmuGUI::Console imguiConsole;
    NES nes;

    // configuration variables
    ImVec4 clear_color = ImVec4(0.286f, 0.706f, 0.569f, 1.00f);

    // gui status
    bool showingDebugger = false;

    // app status
    bool isRunning = false;
    bool isPaused = true;
    bool stepPending = false;
};
