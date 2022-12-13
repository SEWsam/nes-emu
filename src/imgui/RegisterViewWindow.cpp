#include <imgui/RegisterViewWindow.hpp>

#include <imgui.h>

#include <MemMap.hpp>

#include <iostream>
#include <sstream>
#include <deque>
#include <CPU.hpp>
#include <base.hpp>

#include <cstdio>


/**
 * @brief ImGui window for viewing and editing registers, stack, and status..
 * 
 * @param app Reference to current App state
 * @param p_open If p_open != nullptr, shows close button. Boolean set to false when window closed.
 */
void EmuGUI::RegisterViewWindow(App &app, bool *p_open)
{
    // Mutable register view variables. Changes can be pushed to original NES variables
    static uint16_t PC = 0;
    static uint8_t SP = 0;
    static uint8_t A = 0;
    static uint8_t X = 0;
    static uint8_t Y = 0;

    static CPUFlags P{};

    // Mutable view of last stack state. Changes can be pushed to original NES stack.
    static std::deque<uint8_t> stackView;

    /**
     * @brief Address of start of stack
     * @attention non-inclusive of element at SP (next available element)
     * @note Top of decending stack; lowest address
     */
    static uint16_t stackStart = 0;
    /**
     * @brief Address of end of stack
     * @note Bottom of decending stack; highest address
     */
    static constexpr uint16_t stackEnd = CpuMemory::stackBase + 0xFF;   

    // index of selected item in stackView
    static int currentStackItem = 0; // Here we store our selection data as an index.

    /* Actionable GUI state */
    // If views need to be refreshed this fram
    static bool refreshPending = false;
    // If the Emulator entered the paused state before/during the last frame
    static bool wasPausedLastFrame = false;
    // If changes have been made to the views and are out of sync with the NES; poke available
    static bool pokeStaged = false;
    // If staged changes are to be applied
    static bool pokePending = false;



    // Leaving paused state
    if (wasPausedLastFrame && !app.paused)
    {
        wasPausedLastFrame = false;
    }

    // If entering paused state THIS FRAME, trigger a refresh of views
    if (!wasPausedLastFrame && app.paused)
    {
        refreshPending = true;
    }

    // TODO: make step resume and re-pause
    if (app.step)
    {
        refreshPending = true;
    }

    // apply staged changes to NES state
    if (pokePending)
    {
        app.nes.debugger.PC() = PC;
        app.nes.debugger.SP() = SP;
        app.nes.debugger.A() = A;
        app.nes.debugger.X() = X;
        app.nes.debugger.Y() = Y;
        app.nes.debugger.P().raw = P.raw;

        // If the SP has been moved out of range of previous stack view, fill with zeros
        stackStart = CpuMemory::stackBase + SP + 1;
        if (stackView.size() < (stackEnd - stackStart + 1))
            stackView.resize(stackEnd - stackStart + 1);
        
        for (uint16_t i = stackStart; i <= stackEnd; i++)
        {
             app.nes.debugger.memWrite(i, stackView.front());
             stackView.pop_front();
        }

        // poke executed
        pokePending = false;
        // state are now in sync
        pokeStaged = false;
        // refresh for good measure
        refreshPending = true;
    }

    // reset values displayed to match CPU state 
    if (refreshPending)
    {
        SP = app.nes.debugger.SP();           
        PC = app.nes.debugger.PC();
        A = app.nes.debugger.A();
        X = app.nes.debugger.X();
        Y = app.nes.debugger.Y();
        P.raw = app.nes.debugger.P().raw;

        // keep synced with state
        stackStart = CpuMemory::stackBase + SP + 1;
        stackView.clear();
        for (uint16_t i = stackStart; i <= stackEnd; i++)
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
        SP != app.nes.debugger.SP() ||
        A != app.nes.debugger.A()   ||
        X != app.nes.debugger.X()   ||
        Y != app.nes.debugger.Y()   ||
        P.raw != app.nes.debugger.P().raw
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
    ImGui::SameLine();
    // SP (FF)
    ImGui::PushItemWidth(25);
    ImGui::InputScalar("SP", ImGuiDataType_U8, &SP, nullptr, nullptr, "%02x");
    ImGui::PopItemWidth();

    // A, X, & Y (FF)
    ImGui::PushItemWidth(25);
    ImGui::InputScalar("A", ImGuiDataType_U8, &A, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("X", ImGuiDataType_U8, &X, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("Y", ImGuiDataType_U8, &Y, nullptr, nullptr, "%02x");
    ImGui::PopItemWidth();


    // Status
    ImGui::Dummy(ImVec2(0.0f, 50.0f));
    ImGui::Text("Status");
    if(ImGui::BeginTable("Status", 8, ImGuiTableFlags_NoHostExtendX))
    {
        ImGui::TableSetupColumn("N");
        ImGui::TableSetupColumn("V");
        ImGui::TableSetupColumn("-");
        ImGui::TableSetupColumn("B");
        ImGui::TableSetupColumn("D");
        ImGui::TableSetupColumn("I");
        ImGui::TableSetupColumn("Z");
        ImGui::TableSetupColumn("C");
        ImGui::TableHeadersRow();

        ImGui::TableNextRow();
        int n = 7;
        for (int i = 0; i < 8; i++)
        {
            ImGui::TableSetColumnIndex(i);
            char name[2];
            snprintf(name, 2, "%i", (int)nth_bit(P.raw, n));
            ImGui::PushID(i);
            if (ImGui::Button(name))
            {
                set_bit_mut(P.raw, n, !(nth_bit(P.raw, n)));
            }
            ImGui::PopID();
            n--;
        }
        ImGui::EndTable();
    }

    ImGui::EndDisabled();
    ImGui::EndGroup();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(25.0f, 0.0f));
    ImGui::SameLine();

    // Stack group
    ImGui::BeginGroup();
    ImGui::Text("Stack");

    ImGui::BeginDisabled(!(app.running && app.paused));
    if (ImGui::Button("Edit"))
    {
        ImGui::OpenPopup("Edit stack value");
    }
    ImGui::SameLine();
    if (ImGui::Button("Push Value"))
    {
        ImGui::OpenPopup("Push new value");
    }
    ImGui::SameLine();
    if (ImGui::Button("Pop & Discard"))
    {
        stackView.pop_front(); 
        SP++;
        pokeStaged = true;
    }
    ImGui::EndDisabled();

    if (ImGui::BeginListBox("##Stack", ImVec2(-1, 0)))
    {
        for (int i = 0; i < stackView.size(); i++)
        {
            stackStart = CpuMemory::stackBase + SP + 1;

            const bool is_selected = (currentStackItem == i);
            const uint16_t itemAddr = stackStart + i;
            std::stringstream label;
            label << "0x" << std::setfill('0') << std::setw(4) << std::hex << (int)itemAddr << ": " << std::setw(2) << (int)stackView[i];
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


    if (ImGui::BeginPopupModal("Edit stack value", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        static bool refresh = true;
        static uint8_t stackEdit = 0;

        stackStart = CpuMemory::stackBase + SP + 1;
        if (refresh)
        {
            stackEdit = app.nes.debugger.memRead(stackStart + currentStackItem);
            refresh = false;
        }

        ImGui::InputScalar("Value", ImGuiDataType_U8, &stackEdit, nullptr, nullptr, "%02x");

        if (ImGui::Button("OK", ImVec2(100, 0)))
        {
            stackView[currentStackItem] = stackEdit;
            pokeStaged = true;
            refresh = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(100, 0)))
        {
            refresh = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    
    if (ImGui::BeginPopupModal("Push new value", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        static bool refresh = true;
        static uint8_t newValue = 0;

        if (refresh)
        {
            newValue = 0;
            refresh = false;
        }


        ImGui::InputScalar("Value", ImGuiDataType_U8, &newValue, nullptr, nullptr, "%02x");

        if (ImGui::Button("OK", ImVec2(100, 0)))
        {
            stackView.push_front(newValue);
            SP--;
            pokeStaged = true;
            refresh = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(100, 0)))
        {
            refresh = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }


    ImGui::End(); // ImGui::Begin("Registers")
}