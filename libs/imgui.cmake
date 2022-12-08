add_library(IMGUI STATIC)

set(IMGUI_DIR ${CMAKE_CURRENT_LIST_DIR}/imgui)
set(IMGUI_INCLUDE_DIRS 
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_sources(IMGUI
    PRIVATE
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/imgui.cpp
    PRIVATE
        ${IMGUI_DIR}/backends/imgui_impl_sdl.cpp
        ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer.cpp
)

target_include_directories(IMGUI
    PUBLIC ${IMGUI_INCLUDE_DIRS}
    PUBLIC ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(IMGUI PUBLIC ${SDL2_LIBRARIES})
