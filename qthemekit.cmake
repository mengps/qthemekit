# Add the sources to a Qt target. Pass component JSON files to also generate QML value types.
set(QTHEMEKIT_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(qthemekit_add_to target)
    set(src "${QTHEMEKIT_DIR}/src")
    target_sources(${target} PRIVATE "${src}/qthemekitglobal.h" "${src}/themeengine_p.h")
    foreach(name IN ITEMS themeengine themefunctions colorgenerator sizegenerator radiusgenerator systemthemehelper)
        target_sources(${target} PRIVATE "${src}/${name}.h" "${src}/${name}.cpp")
    endforeach()
    target_include_directories(${target} PUBLIC "$<BUILD_INTERFACE:${src}>")
    target_link_libraries(${target} PRIVATE Qt6::Gui)
    get_target_property(type ${target} TYPE)
    if(type STREQUAL "SHARED_LIBRARY" OR type STREQUAL "MODULE_LIBRARY")
        target_compile_definitions(${target} PRIVATE QTHEMEKIT_LIBRARY)
    else()
        target_compile_definitions(${target} PUBLIC QTHEMEKIT_STATIC)
    endif()

    if(NOT ARGN)
        return()
    endif()

    # Generate before AUTOMOC and qmltyperegistrar scan the module.
    set(output "${CMAKE_CURRENT_BINARY_DIR}/${target}_tokens.h")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(generator "${QTHEMEKIT_DIR}/generate_tokens.py")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${generator}" ${ARGN})
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${generator}" "${output}" ${ARGN}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RESULT_VARIABLE status
    )
    if(NOT status EQUAL 0)
        message(FATAL_ERROR "Cannot generate theme tokens for ${output}")
    endif()
    target_sources(${target} PRIVATE "${output}")
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    target_link_libraries(${target} PRIVATE Qt6::Qml)
endfunction()
