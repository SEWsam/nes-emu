add_library(ImGuiFileDialog STATIC)

set(IMGUI_FILEDIALOG_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR}/ImGuiFileDialog)
target_include_directories(ImGuiFileDialog 
    PRIVATE ${IMGUI_FILEDIALOG_INCLUDE_DIRS}
)
target_sources(ImGuiFileDialog 
    PRIVATE ${CMAKE_CURRENT_LIST_DIR}/ImGuiFileDialog/ImGuiFileDialog.cpp
)
