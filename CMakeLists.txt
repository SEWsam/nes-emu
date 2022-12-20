cmake_policy(SET CMP0025 NEW)
cmake_minimum_required(VERSION 3.0.0)
project(NES-EMU VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20 -I /usr/local/include/")

include_directories(include)

include(src/CMakeLists.txt)
include(test/CMakeLists.txt)
# TODO: add more robust dependency checking for ksc and kaitai runtime lib
include(ksy/CMakeLists.txt)
include_directories(${ROM_PARSERS_INCLUDE_DIRS})

include(CTest)
find_package(Catch2 REQUIRED)
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})
find_library(KAITAI_RUNTIME_LIB libkaitai_struct_cpp_stl_runtime.dylib)
include(libs/imgui.cmake)
include(libs/ImGuiFileDialog.cmake)
include_directories(${IMGUI_INCLUDE_DIRS} ${IMGUI_FILEDIALOG_INCLUDE_DIRS})
include(libs/loguru.cmake)
include_directories(${LOGURU_INCLUDE_DIRS})
add_subdirectory(libs/fmt)



add_library(NES_EMU_CORE ${SOURCES} ${ines-cpp-file})
target_link_libraries(NES_EMU_CORE ${KAITAI_RUNTIME_LIB} ImGui loguru fmt::fmt ROMParsers)

add_executable(NES_EMU ${NES_EMU_MAIN})
target_link_libraries(NES_EMU NES_EMU_CORE ${SDL2_LIBRARIES} ImGuiFileDialog)

add_executable(UNIT_TESTS ${TEST_SOURCES})
target_link_libraries(UNIT_TESTS NES_EMU_CORE Catch2::Catch2WithMain)

# Boost support
set(Boost_USE_STATIC_LIBS OFF) 
set(Boost_USE_MULTITHREADED ON)  
set(Boost_USE_STATIC_RUNTIME OFF) 
find_package(Boost COMPONENTS serialization) 

if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS}) 
    target_link_libraries(NES_EMU_CORE ${Boost_LIBRARIES})
endif()

target_compile_definitions(NES_EMU PUBLIC "$<$<CONFIG:DEBUG>:DEBUG>")


enable_testing()
include(Catch)
catch_discover_tests(UNIT_TESTS)


set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)