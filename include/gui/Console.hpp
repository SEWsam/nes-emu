#pragma once
#include <iostream>
#include <vector>

#include <fmt/printf.h>
#include <imgui.h>
#include <loguru.hpp>

namespace EmuGUI {

namespace {
    using GenericLogLevel = int;
}

enum class ConsoleLogLevel {
    FATAL = -3,
    ERROR = -2,
    WARNING = -1,
    INFO = 0,
    INFO_1 = 1,
    INFO_2 = 2,
    INFO_3 = 3,
    INFO_4 = 4,
    INFO_5 = 5,
    INFO_6 = 6,
    INFO_7 = 7,
    INFO_8 = 8,
    INFO_9 = 9
};

struct ConsoleItem {
    std::string message;
    ConsoleLogLevel level;
    ImVec4 color;
    bool hasColor;
};

class Console {
private:
    std::vector<ConsoleItem> items;
    std::vector<const std::string> commands;
    std::vector<std::string> history;
    bool autoScroll;
    bool doScrollToBottom;

public:
    Console();
    ~Console();

    template <typename T, typename... Args>
    void Log(GenericLogLevel level, T&& fmt, Args&&... args)
    {
        ConsoleItem consoleItem;
        ConsoleLogLevel logLevel { level };
        switch (logLevel) {
        case ConsoleLogLevel::ERROR:
            consoleItem.color = ImVec4(1.0f, 0.4f, 0.4f, 1.0f);
            consoleItem.hasColor = true;
            break;
        case ConsoleLogLevel::WARNING:
            consoleItem.color = ImVec4(0.97f, 0.85f, 0.49f, 1.0f);
            consoleItem.hasColor = true;
            break;
        default:
            consoleItem.color = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            consoleItem.hasColor = false;
            break;
        }
        std::string msg = fmt::sprintf(std::forward<T>(fmt), std::forward<Args>(args)...);
        consoleItem.message = msg;
        items.push_back(consoleItem);
    }

    void Draw(const char* title, bool* p_open);
};
}