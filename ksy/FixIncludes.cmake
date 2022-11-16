function(fix_includes source_path header_path include_dir_root)
    function(fix_kaitai_includes data_ref)
        set(data ${${data_ref}})
        # Isolate kaitai header name + extra garbage
        string(REGEX REPLACE "(.+#include )\"(kaitai.+)" "\\2" header_p1 "${data}")
        # Isolate garbage from data
        string(REGEX MATCH "(\".+)" garbage "${header_p1}")
        # Remove garbage from header name 
        string(REPLACE "${garbage}" "" header "${header_p1}")

        # Make header inclusion global in original data
        string(REPLACE "#include \"${header}\"" "#include <${header}>" data "${data}")
        set(${data_ref} ${data} PARENT_SCOPE)
    endfunction()

    # Get contents of header
    file(READ "${header_path}" header_data)
    fix_kaitai_includes(header_data)
    file(WRITE "${header_path}" "${header_data}")

    # Get contents of source
    file(READ "${source_path}" source_data)
    fix_kaitai_includes(source_data)

    cmake_path(RELATIVE_PATH header_path BASE_DIRECTORY ${include_dir_root} OUTPUT_VARIABLE rel_header_path)
    cmake_path(GET header_path FILENAME header_name)
    string(REPLACE "#include \"${header_name}\"" "#include <${rel_header_path}>" source_data "${source_data}")

    file(WRITE "${source_path}" "${source_data}")
    

endfunction()
fix_includes(${SOURCE_PATH} ${HEADER_PATH} ${INCLUDE_DIR})