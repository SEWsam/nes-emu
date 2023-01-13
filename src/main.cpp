/**
 * @file main.cpp
 * @author Samuel Wirth (sewsam.software@gmail.com)
 * @brief Emulator entry point
 * @version 0.1
 * @date 2022-10-05
 *
 * @copyright Copyright (c) 2022
 *
 */
#include <App.hpp>
#include <gui/Console.hpp>
#include <gui/ControlPanel.hpp>

#include <cstdio>
#include <iostream>

#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl.h>
#include <imgui_impl_sdlrenderer.h>

#include <ImGuiFileDialog.h>

#include <loguru.hpp>

#if !SDL_VERSION_ATLEAST(2, 0, 17)
#error This backend requires SDL 2.0.17+ because of SDL_RenderGeometry() function
#endif

void logToConsole(void* user_data, const loguru::Message& message)
{
    EmuGUI::Console* console = reinterpret_cast<EmuGUI::Console*>(user_data);
    int logType;
    switch (message.verbosity) {
    case loguru::Verbosity_WARNING:
        logType = 2;
        break;
    case loguru::Verbosity_ERROR:
        logType = 3; 
        break;
    case loguru::Verbosity_INFO:
    default:
        logType = 4;
        break;
    }
    console->Log(logType, "%s%s", message.prefix, message.message);
}

// Main code
int main(int argc, char** argv)
{
    App app {};
    loguru::add_callback("imguiConsole", logToConsole, &app.imguiConsole, loguru::Verbosity_INFO);
    loguru::init(argc, argv);
    LOG_F(INFO, "-- %s", AppInfo::appName);
    LOG_F(INFO, "-- %s", AppInfo::copyright);
    LOG_F(INFO, "-- Version: %s", AppInfo::version);
    LOG_F(INFO, "-----------------------------------");


    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        LOG_F(ERROR, "Error initializing SDL: %s", SDL_GetError());
        return 1;
    }
    LOG_F(INFO, "SDL Initialized.");

    // Setup window
    SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Window* window = SDL_CreateWindow(AppInfo::appName, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480, window_flags);
    LOG_F(INFO, "Created Window.");

    // Setup SDL_Renderer instance
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        LOG_F(ERROR, "Error creating SDL_Renderer!");
        return 1;
    }
    LOG_F(INFO, "Created Renderer.");
    // SDL_RendererInfo info;
    // SDL_GetRendererInfo(renderer, &info);
    // SDL_Log("Current SDL_Renderer: %s", info.name);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    // io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    // io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    app.imguiConsole.LoadConfig();
    app.imguiConsole.RegisterCommand("add", [&](int a, int b) {
        int answer = a + b;
        app.imguiConsole.Log(EmuGUI::ConsoleItemType::LOG, "%i", answer);
    }, EmuGUI::ConsoleArg<int>("a"), EmuGUI::ConsoleArg<int>("b"));

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    // ImGui::StyleColorsLight();

    // Setup Platform/Renderer backends
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer_Init(renderer);


    // Main loop
    bool done = false;
    while (!done) {
        // Poll and handle events (inputs, window resize, etc.)
        // You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
        // - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
        // - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
        // Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT)
                done = true;
            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(window))
                done = true;
        }

        // Start the Dear ImGui frame
        ImGui_ImplSDLRenderer_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        {
            if (ImGui::BeginMainMenuBar()) {
                if (ImGui::BeginMenu("File")) {
                    if (ImGui::MenuItem("Open ROM", "CTRL+O")) {
                        ImGuiFileDialog::Instance()->OpenDialog("ChooseRomFile", "Choose ROM", ".nes", ".");
                    }
                    if (ImGui::BeginMenu("Open Recent ROMs")) {
                        ImGui::EndMenu();
                    }
                    ImGui::Separator();
                    if (ImGui::MenuItem("Quit", "Alt+F4")) {
                        done = true;
                    }
                    ImGui::EndMenu();
                }
                if (ImGui::BeginMenu("Edit")) {
                    ImGui::EndMenu();
                }
                ImGui::EndMainMenuBar();
            }

            if (ImGuiFileDialog::Instance()->Display("ChooseRomFile")) {
                if (ImGuiFileDialog::Instance()->IsOk()) {
                    fs::path romPath = ImGuiFileDialog::Instance()->GetFilePathName();
                    app.nes.loadCartridge(romPath);
                }
                ImGuiFileDialog::Instance()->Close();
            }
        }

        {
            EmuGUI::ControlPanel(app);

            if (app.stepPending) {
                app.stepPending = false;
            }
        }

        // Rendering
        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, (Uint8)(app.clearColor.x * 255), (Uint8)(app.clearColor.y * 255), (Uint8)(app.clearColor.z * 255), (Uint8)(app.clearColor.w * 255));
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer_RenderDrawData(ImGui::GetDrawData());
        SDL_RenderPresent(renderer);
    }

    // Cleanup
    loguru::remove_callback("imguiConsole");
    ImGui_ImplSDLRenderer_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}