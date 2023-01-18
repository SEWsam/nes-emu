// Derived from https://github.com/rmxbalanque/imgui-console , licensed under the MIT License
// -- Original License --
// Copyright (c) 2020 - present, Roland Munguia
// Distributed under the MIT License (http://opensource.org/licenses/MIT)
#pragma once

#include <iostream>
#include <array>
#include <vector>
#include <imgui.h>
#include <memory>
#include <unordered_map>
#include <tuple>
#include <functional>
#include <type_traits>

#include <loguru.hpp>
#include <fmt/printf.h>
#include <boost/lexical_cast.hpp>

struct ImGuiSettingsHandler;

namespace EmuGUI {
enum class ConsoleItemType {
    COMMAND = 0, //!< Color for command logs
    LOG, //!< Color for in-command logs
    WARNING, //!< Color for warnings logs
    ERROR, //!< Color for error logs
    INFO, //!< Color for info logs
};

struct ConsoleItem {
    std::string message;
    uint timestamp;
    ConsoleItemType type;
};

template <typename T>
class ConsoleArg {
public:
    ConsoleArg(const std::string name) 
        : argName(name)
    {
    }
    const std::string argName;
    using ValueType = std::remove_cv_t<std::remove_reference_t<T>>; 
    T argValue;
};

class Command {
public:
    virtual ~Command() = default;
    virtual void operator()(std::string& input) = 0;
};

template <typename Func, typename ...Args>
class InvokableCommand : public Command {
public:
    InvokableCommand(const std::string name, Func func, Args... args)
        : commandName(name), function(func), commandArgs(args...)
    {
    }

    void operator()(std::string& input) override
    {
        constexpr auto argSize = sizeof... (Args);
        try {
            parse(input, std::make_index_sequence<argSize>{});
            call(std::make_index_sequence<argSize>{});
        } catch (const boost::wrapexcept<boost::bad_lexical_cast>& e) {
            LOG_F(ERROR, "Invalid argument type.");
            return;
        } catch (const std::invalid_argument& e) {
            LOG_F(ERROR, "%s", e.what());
            return;
        } catch(const std::exception& e) {
            LOG_F(ERROR, "%s", e.what());
            throw;
        } catch (...) {
            LOG_F(ERROR, "Unknown Error");
            throw;
        }
    }

private:
    std::string commandName;
    std::function<void(typename Args::ValueType...)> function;
    std::tuple<Args...> commandArgs;

    template <std::size_t... Is>
    void parse(const std::string& input, const std::index_sequence<Is...>&seq)
    {
        auto strArgs = re_split(input, "('.*?'|\".*?\"|\\S+)");

        if (strArgs.size() < seq.size()) {
            throw std::invalid_argument("Too few arguments for command '" + commandName + "'");
        } else if (strArgs.size() > seq.size()) {
            throw std::invalid_argument("Too many arguments for command '" + commandName + "'");
        }

        ([&]<typename T>(T& c)
        {
            auto tokenRaw = strArgs[Is];
            auto token = re_replace(tokenRaw, "^[\"']|[\"']$", "");
            c.argValue = boost::lexical_cast<typename T::ValueType>(token);
        } 
        (std::get<Is>(commandArgs)), ...);
    }

    template <std::size_t... Is>
    void call(const std::index_sequence<Is...>&)
    {
        function((std::get<Is>(commandArgs).argValue)...);
    }
};

template <typename Func>
class InvokableCommand<Func> : public Command {
public:
    InvokableCommand(const std::string name, Func func) 
        : commandName(name), function(func), commandArgs(ConsoleArg<std::nullptr_t>(""))
    {
    }

    void operator()(std::string& input) final
    {
        auto strArgs = re_split(input, "('.*?'|\".*?\"|\\S+)");
        if (strArgs.size() > 1) {
            LOG_F(ERROR, "Too many arguments for command '%s'", commandName.c_str());
            return;
        }

        function();
    }
private:
    std::string commandName;
    std::function<void(void)> function;
    std::tuple<ConsoleArg<std::nullptr_t>> commandArgs;
};

class Console {
public:
    explicit Console(size_t inputBufSize = 256);

    void LoadConfig();

    template <typename Func, typename ...Args>
    void RegisterCommand(const std::string name, Func function, Args... args)
    {
        commands[name] = std::make_unique<InvokableCommand<Func, Args...>>(name, std::forward<Func>(function), std::forward<Args>(args)...);
    }

    template <typename T, typename... Args>
    void Log(ConsoleItemType level, T&& fmt, Args&&... args)
    {
        ConsoleItem consoleItem;
        consoleItem.type = level;
        std::string msg = fmt::sprintf(std::forward<T>(fmt), std::forward<Args>(args)...);
        consoleItem.message = msg;
        items.push_back(consoleItem);
    }
    
    template <typename T, typename... Args>
    void Log(int level, T&& fmt, Args&&... args)
    {
        Log<T, Args...>(ConsoleItemType {level}, std::forward<T>(fmt), std::forward<Args>(args)...);
    }

    void Draw(const char* title, bool* p_open);

private:
    std::string consoleName = "Console";

    size_t historyIndex;

    std::unordered_map<std::string, std::unique_ptr<Command>> commands;

    std::string buffer; // Input buffer.
    ImGuiTextFilter textFilter; // Logging filer.
    bool useAutoScroll; // Auto scroll flag.
    bool useColoredOutput; // Colored output flag.
    bool doScrollToBottom; // Scroll to bottom after is command is ran
    bool showFilterBar; // Filter bar flag.
    bool showTimeStamps; // Display time stamps flag

    std::vector<ConsoleItem> items;
    std::vector<std::string> history;

    // Console Internals
    void RunCommand(const std::string& input);

    void InitIniSettings();
    void DefaultSettings();
    void RegisterBuiltins();

    void MenuBar(); //!< Console menu bar
    void FilterBar(); //!< Console filter bar
    void InputBar(); //!< Console input bar
    void LogWindow(); //!< Console log


    // Window appearance.

    float windowAlpha; //!< Window transparency

    enum COLOR_PALETTE {
        // This four have to match the csys item type enum.

        COL_COMMAND = 0, //!< Color for command logs
        COL_LOG, //!< Color for in-command logs
        COL_WARNING, //!< Color for warnings logs
        COL_ERROR, //!< Color for error logs
        COL_INFO, //!< Color for info logs

        COL_TIMESTAMP, //!< Color for timestamps

        COL_COUNT //!< For bookkeeping purposes
    };

    std::array<ImVec4, COL_COUNT> colorPalette; //!< Container for all available colors

    // ImGui Console Window.

    static int InputCallback(ImGuiInputTextCallbackData* data); //!< Console input callback
    bool m_WasPrevFrameTabCompletion = false; //!< Flag to determine if previous input was a tab completion
    std::vector<std::string> m_CmdSuggestions; //!< Holds command suggestions from partial completion

    // Save data inside .ini

    bool loadedFromIni = false;

    static void SettingsHandler_ClearALl(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

    static void SettingsHandler_ReadInit(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

    static void* SettingsHandler_ReadOpen(ImGuiContext* ctx, ImGuiSettingsHandler* handler, const char* name);

    static void SettingsHandler_ReadLine(ImGuiContext* ctx, ImGuiSettingsHandler* handler, void* entry, const char* line);

    static void SettingsHandler_ApplyAll(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

    static void SettingsHandler_WriteAll(ImGuiContext* ctx, ImGuiSettingsHandler* handler, ImGuiTextBuffer* buf);


    static void HelpMaker(const char* desc);
};

// class ImGuiConsole {
// public:

// protected:
//     size_t m_HistoryIndex; //!< Command history index.

//     // Dear ImGui  ////////////////////////////////////////////////////////////

//     // Main

//     std::string m_Buffer; //!< Input buffer.
//     std::string m_ConsoleName; //!< Console name string buffer.
//     ImGuiTextFilter m_TextFilter; //!< Logging filer.
//     bool m_AutoScroll; //!< Auto scroll flag.
//     bool m_ColoredOutput; //!< Colored output flag.
//     bool m_ScrollToBottom; //!< Scroll to bottom after is command is ran
//     bool m_FilterBar; //!< Filter bar flag.
//     bool m_TimeStamps; //!< Display time stamps flag

//     std::vector<ConsoleItem> Items;


//     void InitIniSettings(); //!< Initialize Ini Settings handler
//     void DefaultSettings(); //!< Restore console default settings
//     void RegisterBuiltins(); //!< Register built-in console commands




// };
}