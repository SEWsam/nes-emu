set(INES_CPP_TEMP ${CMAKE_CURRENT_LIST_DIR}/ines.cpp)
set(INES_H_TEMP ${CMAKE_CURRENT_LIST_DIR}/ines.h)
set(INES_CPP_OUT ${CMAKE_CURRENT_SOURCE_DIR}/src/ROMParsers/ines.cpp)
set(INES_H_OUT ${CMAKE_CURRENT_SOURCE_DIR}/include/ROMParsers/ines.h)
get_property(include_dir DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY INCLUDE_DIRECTORIES)

# Ensures output files always exist (build target rule if output missing)
add_custom_target(BuildInesParsers ALL DEPENDS ${INES_CPP_OUT} ${INES_H_OUT} ${INES_CPP_TEMP} ${INES_H_TEMP}
    COMMAND ${CMAKE_COMMAND}
        -DHEADER_PATH=${INES_H_OUT}
        -DSOURCE_PATH=${INES_CPP_OUT}
        -DINCLUDE_DIR=${include_dir}
        -P ${CMAKE_CURRENT_LIST_DIR}/FixIncludes.cmake
    COMMENT "Fixing inclusion references in struct parsers..."
)

# re-compile if dependency changed 
add_custom_command(OUTPUT ${INES_CPP_TEMP} ${INES_H_TEMP}
    # ines parser
    COMMAND kaitai-struct-compiler -t cpp_stl --outdir ${CMAKE_CURRENT_LIST_DIR} ${CMAKE_CURRENT_LIST_DIR}/ines.ksy
    DEPENDS 
        ${CMAKE_CURRENT_LIST_DIR}/ines.ksy

    COMMENT "Compiling Kaitai struct parsers..."
)
add_custom_command(OUTPUT ${INES_CPP_OUT} ${INES_H_OUT} 
    # ines parser (source, header)

    COMMAND ${CMAKE_COMMAND} -E copy ${INES_CPP_TEMP} ${INES_CPP_OUT}
    COMMAND ${CMAKE_COMMAND} -E copy ${INES_H_TEMP} ${INES_H_OUT}

    # gen header, gen source, parser source
    DEPENDS 
        ${INES_CPP_TEMP} ${INES_H_TEMP} ${CMAKE_CURRENT_LIST_DIR}/ines.ksy
    
    COMMENT "Copying struct parsers to project sources..."
)