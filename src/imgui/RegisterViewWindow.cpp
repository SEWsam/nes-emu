#include <imgui/RegisterViewWindow.hpp>

#include <imgui.h>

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
    ImGui::Begin("Registers", p_open, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::BeginGroup();
    ImGui::PushItemWidth(50);
    ImGui::InputScalar("PC", ImGuiDataType_U16, &PC, nullptr, nullptr, "%04x");
    ImGui::PopItemWidth();

    ImGui::PushItemWidth(25);
    ImGui::InputScalar("A", ImGuiDataType_U16, &A, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("X", ImGuiDataType_U8, &X, nullptr, nullptr, "%02x");
    ImGui::SameLine();
    ImGui::InputScalar("Y", ImGuiDataType_U8, &Y, nullptr, nullptr, "%02x");
    ImGui::PopItemWidth();
    ImGui::EndGroup();

    ImGui::SameLine();
    ImGui::BeginGroup();
    ImGui::EndGroup();
    ImGui::Separator();

    if (ImGui::Button("Poke"))
    {

    }
    ImGui::SameLine();
    if (ImGui::Button("Discard"))
    {

    }
    ImGui::End();
}