#include <gui/Console.hpp>

#include <format>

void EmuGUI::Console::draw(const char* title, bool* p_open)
{
    ImGui::Begin(title, p_open);

    const float reservedFooterHeight = ImGui::GetStyle().ItemSpacing.y + ImGui::GetFrameHeightWithSpacing();
    if (ImGui::BeginChild("ConsoleScrolling", ImVec2(0, -reservedFooterHeight), false, ImGuiWindowFlags_HorizontalScrollbar)) {
        for (auto& item : items) {
            if (item.hasColor) 
                ImGui::PushStyleColor(ImGuiCol_Text, item.color);
            ImGui::TextUnformatted(item.message.c_str());
            if (item.hasColor)
                ImGui::PopStyleColor();
        }

        if (doScrollToBottom || (autoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY()))
            ImGui::SetScrollHereY(1.0f);
        doScrollToBottom = false;
    }
    ImGui::EndChild();
    ImGui::Separator();
    ImGui::End();
}