# Optional internal HEX files which the MCM can program from its own flash (see README.md).
# Every *.hex file in this folder is embedded (at most 5, in alphabetical order). The label shown
# in the web UIs is the file name without .hex, or the first line of a .txt file with the same name.
set(INTERNAL_HEX_MAX_SLOTS 5)
set(INTERNAL_HEX_MAX_LABEL 80)

set(INTERNAL_HEX_EMBED "")
set(INTERNAL_HEX_LABELS "")

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    # CONFIGURE_DEPENDS: adding, removing or renaming a HEX file reconfigures the build
    file(GLOB INTERNAL_HEX_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/*.hex")
    list(SORT INTERNAL_HEX_FILES CASE INSENSITIVE)
    list(LENGTH INTERNAL_HEX_FILES INTERNAL_HEX_COUNT)
    if(INTERNAL_HEX_COUNT GREATER INTERNAL_HEX_MAX_SLOTS)
        message(FATAL_ERROR "internal_hex: ${INTERNAL_HEX_COUNT} HEX files found, at most "
                            "${INTERNAL_HEX_MAX_SLOTS} are supported. Remove files from ${CMAKE_CURRENT_LIST_DIR}")
    endif()

    set(slot 0)
    foreach(hex_file ${INTERNAL_HEX_FILES})
        math(EXPR slot "${slot} + 1")
        # the embedded symbol name is derived from the file name, so embed a copy with a fixed name
        set(slot_file "${CMAKE_CURRENT_BINARY_DIR}/internal_hex/slot${slot}.hex")
        configure_file("${hex_file}" "${slot_file}" COPYONLY)
        list(APPEND INTERNAL_HEX_EMBED "${slot_file}")

        get_filename_component(hex_name "${hex_file}" NAME)
        get_filename_component(label "${hex_file}" NAME_WLE)
        get_filename_component(hex_dir "${hex_file}" DIRECTORY)
        set(label_file "${hex_dir}/${label}.txt")
        if(EXISTS "${label_file}")
            file(STRINGS "${label_file}" label LIMIT_COUNT 1)
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${label_file}")
        endif()
        # quotes and backslashes would break the C string, semicolons the CMake list
        string(REGEX REPLACE "[\";\\\\]" "" label "${label}")
        string(STRIP "${label}" label)
        string(SUBSTRING "${label}" 0 ${INTERNAL_HEX_MAX_LABEL} label)
        if(label STREQUAL "")
            set(label "${hex_name}")
        endif()
        message(STATUS "Embedding internal HEX file ${slot}: ${hex_name} (label: ${label})")
        list(APPEND INTERNAL_HEX_LABELS "${slot}|${label}")
    endforeach()
endif()

idf_component_register(
    SRCS "src/internal_hex.c"
    INCLUDE_DIRS "include"
    EMBED_TXTFILES ${INTERNAL_HEX_EMBED}
    REQUIRES intelhex
)

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    foreach(entry ${INTERNAL_HEX_LABELS})
        string(FIND "${entry}" "|" sep)
        string(SUBSTRING "${entry}" 0 ${sep} slot)
        math(EXPR label_start "${sep} + 1")
        string(SUBSTRING "${entry}" ${label_start} -1 label)
        target_compile_definitions(${COMPONENT_LIB} PRIVATE
                                   MCM_INTERNAL_HEX_SLOT${slot}=1
                                   MCM_INTERNAL_HEX_LABEL${slot}="${label}")
    endforeach()
endif()
