include(${CMAKE_CURRENT_LIST_DIR}/debug/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/ROMParsers/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/imgui/CMakeLists.txt)

list(APPEND SOURCES 
    ${CMAKE_CURRENT_LIST_DIR}/CPU.cpp 
    ${CMAKE_CURRENT_LIST_DIR}/PPU.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Opcode.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Bus.cpp
    ${CMAKE_CURRENT_LIST_DIR}/NES.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Cartridge.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Mapper0.cpp
)

set(NES_EMU_MAIN ${CMAKE_CURRENT_LIST_DIR}/main.cpp)