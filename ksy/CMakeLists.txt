add_library(ROMParsers STATIC)
set(ROM_PARSERS_DIR ${CMAKE_CURRENT_LIST_DIR}/ksy)
set(ROM_PARSERS_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR})

# Source generation
add_custom_target(GenerateROMParsers
    DEPENDS 
        ${ROM_PARSERS_DIR}/ines.cpp
        ${ROM_PARSERS_DIR}/ines.h
)

add_custom_command(OUTPUT ${ROM_PARSERS_DIR}/ines.cpp ${ROM_PARSERS_DIR}/ines.h
    COMMAND kaitai-struct-compiler -t cpp_stl --outdir ${CMAKE_CURRENT_LIST_DIR}/ksy ${CMAKE_CURRENT_LIST_DIR}/ines.ksy
    DEPENDS 
        ${CMAKE_CURRENT_LIST_DIR}/ines.ksy
    COMMENT "Generating Kaitai struct parsers..."
)

# library build - depends on generated files

add_dependencies(ROMParsers GenerateROMParsers)

target_sources(ROMParsers 
    PRIVATE 
        ${ROM_PARSERS_DIR}/ines.cpp
)

target_include_directories(ROMParsers
    PUBLIC ${ROM_PARSERS_DIR}
)