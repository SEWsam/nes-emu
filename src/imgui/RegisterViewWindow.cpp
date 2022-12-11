#include <imgui/RegisterViewWindow.hpp>

#include <imgui.h>

#include <MemMap.hpp>

#include <iostream>
#include <sstream>


void EmuGUI::RegisterViewWindow(App &app, bool *p_open)
{
    // TODO: Behavior:
    /*
        * Poke and discard start disabled
        * Set Registers on start to match NES state
        * If Registers changed, detect change:
            - Enable Poke and discard
            - If poked, update NES state and keep changes
            - If discarded, revert to current NES state and disable buttons
        * When emulator paused, update values with current state
            - If poke pending, wait until changes discarded until reverting to state
    */

    static uint16_t PC = 0;
    static uint8_t A = 0;
    static uint8_t X = 0;
    static uint8_t Y = 0;

    static std::vector<uint8_t> stackView;
    static uint16_t stackLowest = CpuMemory::stackBase + app.nes.debugger.PC() + 1;
    static uint16_t stackHighest = CpuMemory::stackBase + 0xFF;                     
    static int currentStackItem = 0; // Here we store our selection data as an index.

    static bool refreshPending = false;
    static bool wasPausedLastFrame = false;
    static bool pokeStaged = false;
    static bool pokePending = false;



    // update state when app is resumed
    if (wasPausedLastFrame && !app.paused)
    {
        wasPausedLastFrame = false;
    }

    // refresh on first frame after paused    
    if (!wasPausedLastFrame && app.paused)
    {
        refreshPending = true;
    }

    // poke button hit after changes staged, update values
    if (pokePending)
    {
        app.nes.debugger.PC() = PC;
        app.nes.debugger.A() = A;
        app.nes.debugger.X() = X;
        app.nes.debugger.Y() = Y;
        pokePending = false;
        pokeStaged = false;
    }

    // reset values displayed to match CPU state 
    if (refreshPending)
    {
        PC = app.nes.debugger.PC();
        A = app.nes.debugger.A();
        X = app.nes.debugger.X();
        Y = app.nes.debugger.Y();

        stackView.clear();
        for (uint16_t i = stackHighest; i < stackLowest; i--)
        {
            stackView.push_back(app.nes.debugger.memRead(i));
        }

        pokeStaged = false;
        wasPausedLastFrame = true;
        refreshPending = false;
    }

    // changes detected after refresh == poke changes staged
    if (
        PC != app.nes.debugger.PC() ||
        A != app.nes.debugger.A()   ||
        X != app.nes.debugger.X()   ||
        Y != app.nes.debugger.Y()
    )
    {
        pokeStaged = true;
    }

    // Window
    ImGui::Begin("Registers", p_open, ImGuiWindowFlags_AlwaysAutoResize);

    // Registers group
    ImGui::BeginGroup();
    ImGui::Text("Registers");
    ImGui::BeginDisabled(!(app.running && app.paused));

    // PC (FFFF)
    ImGui::PushItemWidth(50);
    ImGui::InputScalar("PC", ImGuiDataType_U16, &PC, nullptr, nullptr, "%04x");
    ImGui::PopItemWidth();

    // A, X, & Y (FF)
    ImGui::PushItemWidth(25);
    ImGui::InputScalar("A", ImGuiDataType_U8, &A, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("X", ImGuiDataType_U8, &X, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("Y", ImGuiDataType_U8, &Y, nullptr, nullptr, "%02x");
    ImGui::PopItemWidth();

    ImGui::EndDisabled();
    ImGui::EndGroup();

    ImGui::SameLine();

    // Stack group
    ImGui::BeginGroup();
    ImGui::Text("Stack");
    if (ImGui::BeginListBox("##Stack"))
    {
        for (int i = 0; i < stackView.size(); i++)
        {
            const bool is_selected = (currentStackItem == i);
            const uint16_t itemAddr = stackLowest + i;
            std::stringstream label;
            label << std::hex << (int)itemAddr << ": " << (int)app.nes.debugger.memRead(itemAddr);
            if (ImGui::Selectable(label.str().c_str(), is_selected))
            {
                currentStackItem = i;
            }

            // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
            if (is_selected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndListBox();
    }

    ImGui::EndGroup();
    ImGui::Separator();

    // Poking values
    ImGui::BeginDisabled(!(app.running && app.paused && pokeStaged));
    if (ImGui::Button("Poke"))
    {
        pokePending = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Discard"))
    {
        refreshPending = true;
    }
    ImGui::EndDisabled();

    ImGui::End(); // ImGui::Begin("Registers")
}