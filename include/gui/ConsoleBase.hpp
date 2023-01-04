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

#include <boost/lexical_cast.hpp>

struct ImGuiSettingsHandler;

enum class ConsoleLogLevel {
    ERROR = -2,
    WARNING = -1,
    INFO = 0
};

struct ConsoleItem {
    std::string message;
    ImVec4 color;
    bool hasColor;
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
    void parse(const std::string& input, const std::index_sequence<Is...>&)
    {
        auto strArgs = re_split(input, std::regex{"\\s+"});
        ([&]<typename T>(T& c)
        {
            auto token = strArgs[Is];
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
        auto strArgs = re_split(input, std::regex{"\\s+"});
        if (strArgs.size() > 1) {
            LOG_F(ERROR, "Too many arguments.");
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
    std::unordered_map<std::string, std::unique_ptr<Command>> commands;


    template <typename Func, typename ...Args>
    void RegisterCommand(const std::string name, Func function, Args... args)
    {
        commands[name] = std::make_unique<InvokableCommand<Func, Args...>>(name, std::forward<Func>(function), std::forward<Args>(args)...);
    }

    template <typename T, typename... Args>
    void Log(int level, T&& fmt, Args&&... args)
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


    void RegisterBuiltins();
    void Draw();

private:
    size_t historyIndex;

    std::string buffer; // Input buffer.
    ImGuiTextFilter textFilter; // Logging filer.
    bool useAutoScroll; // Auto scroll flag.
    bool useColoredOutput; // Colored output flag.
    bool doScrollToBottom; // Scroll to bottom after is command is ran
    bool useFilterBar; // Filter bar flag.
    bool showTimeStamps; // Display time stamps flag

    std::vector<ConsoleItem> items;

};

// class ImGuiConsole {
// public:
//     /*!
//      * \brief Construct an imgui console
//      * \param c_name Name of the console
//      * \param inputBufferSize Maximum input buffer size
//      */
//     explicit ImGuiConsole(std::string c_name = "imgui-console", size_t inputBufferSize = 256);

//     // template <typename T, typename... Args>
//     // void Log(int level, T&& fmt, Args&&... args)
//     // {
//     //     ConsoleItem consoleItem;
//     //     ConsoleLogLevel logLevel { level };
//     //     switch (logLevel) {
//     //     case ConsoleLogLevel::ERROR:
//     //         consoleItem.color = ImVec4(1.0f, 0.4f, 0.4f, 1.0f);
//     //         consoleItem.hasColor = true;
//     //         break;
//     //     case ConsoleLogLevel::WARNING:
//     //         consoleItem.color = ImVec4(0.97f, 0.85f, 0.49f, 1.0f);
//     //         consoleItem.hasColor = true;
//     //         break;
//     //     default:
//     //         consoleItem.color = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
//     //         consoleItem.hasColor = false;
//     //         break;
//     //     }
//     //     std::string msg = fmt::sprintf(std::forward<T>(fmt), std::forward<Args>(args)...);
//     //     consoleItem.message = msg;
//     //     items.push_back(consoleItem);
//     // }

//     /*!
//      * \brief Render the Dear ImGui Console
//      */
//     void Draw();

//     /*!
//      * \brief Console system which handles the console functionality (Logging, Commands, History, Scripts, etc).
//      * \return System Obj
//      */

// protected:
//     // Console ////////////////////////////////////////////////////////////////

//     struct {} m_ConsoleSystem;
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

//     template <typename Func, typename ...Args>
//     void RegisterCommand(const std::string name, const std::string description, Func function, Args... args)
//     {

//     }

//     void InitIniSettings(); //!< Initialize Ini Settings handler
//     void DefaultSettings(); //!< Restore console default settings
//     void RegisterBuiltins(); //!< Register built-in console commands

//     void MenuBar(); //!< Console menu bar
//     void FilterBar(); //!< Console filter bar
//     void InputBar(); //!< Console input bar
//     void LogWindow(); //!< Console log

//     static void HelpMaker(const char* desc);

//     // Window appearance.

//     float m_WindowAlpha; //!< Window transparency

//     enum COLOR_PALETTE {
//         // This four have to match the csys item type enum.

//         COL_COMMAND = 0, //!< Color for command logs
//         COL_LOG, //!< Color for in-command logs
//         COL_WARNING, //!< Color for warnings logs
//         COL_ERROR, //!< Color for error logs
//         COL_INFO, //!< Color for info logs

//         COL_TIMESTAMP, //!< Color for timestamps

//         COL_COUNT //!< For bookkeeping purposes
//     };

//     std::array<ImVec4, COL_COUNT> m_ColorPalette; //!< Container for all available colors

//     // ImGui Console Window.

//     static int InputCallback(ImGuiInputTextCallbackData* data); //!< Console input callback
//     bool m_WasPrevFrameTabCompletion = false; //!< Flag to determine if previous input was a tab completion
//     std::vector<std::string> m_CmdSuggestions; //!< Holds command suggestions from partial completion

//     // Save data inside .ini

//     bool m_LoadedFromIni = false;

//     static void SettingsHandler_ClearALl(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

//     static void SettingsHandler_ReadInit(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

//     static void* SettingsHandler_ReadOpen(ImGuiContext* ctx, ImGuiSettingsHandler* handler, const char* name);

//     static void SettingsHandler_ReadLine(ImGuiContext* ctx, ImGuiSettingsHandler* handler, void* entry, const char* line);

//     static void SettingsHandler_ApplyAll(ImGuiContext* ctx, ImGuiSettingsHandler* handler);

//     static void SettingsHandler_WriteAll(ImGuiContext* ctx, ImGuiSettingsHandler* handler, ImGuiTextBuffer* buf);
// };