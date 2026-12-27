# SID as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations. The original's CMakeLists.txt builds
# with its own JUCE for desktop systems.
cmake_minimum_required(VERSION 3.25)
project(sid-wclap VERSION 1.1.10 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="SID" JucePlugin_Desc="SID" JucePlugin_Manufacturer="SocaLabs" JucePlugin_ManufacturerWebsite="https://socalabs.com/"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=1 JucePlugin_WantsMidiInput=1
    JucePlugin_ProducesMidiOutput=0 JucePlugin_IsMidiEffect=0 JucePlugin_EditorRequiresKeyboardFocus=1)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/plugin/Source")
set(BUNDLE "${CMAKE_BINARY_DIR}/sid.wclap")
file(GLOB RESID CONFIGURE_DEPENDS "${SRC}/3rdparty/resid-0.16/*.cc")
set(SOURCES "${SRC}/PluginProcessor.cpp" "${CMAKE_CURRENT_LIST_DIR}/gin/gin.cpp" ${RESID})

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    circuit_forge_binary_data(WEB_FONTS WebFonts "${CIRCUIT_FORGE}/.toolchains/fonts/DejaVuSans.ttf")
    add_executable(plugin_editor editor.cpp ${SOURCES} "${SRC}/PluginEditor.cpp" ${WEB_FONTS})
    set(TARGET plugin_editor)
    # Where the original's Linux package puts them
    file(GLOB PRESETS CONFIGURE_DEPENDS "${ROOT}/plugin/Resources/Presets/*.xml")
    foreach(PRESET IN LISTS PRESETS)
        cmake_path(GET PRESET FILENAME NAME)
        target_link_options(plugin_editor PRIVATE "SHELL:--embed-file \"${PRESET}@/usr/share/SocaLabs/SID/Presets/${NAME}\"")
    endforeach()
    set_property(TARGET plugin_editor PROPERTY LINK_DEPENDS ${PRESETS})
    circuit_forge_editor(plugin_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    add_executable(plugin_module module.cpp ${SOURCES} "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_compile_definitions(plugin_module PRIVATE GIN_HEADLESS=1)
    set(TARGET plugin_module)
    circuit_forge_module(plugin_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET plugin_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/LICENSE" "${BUNDLE}/LICENSE" VERBATIM)
endif()

target_include_directories(${TARGET} PRIVATE "${CMAKE_CURRENT_LIST_DIR}" "${CMAKE_CURRENT_LIST_DIR}/shim" "${SRC}"
    "${ROOT}/modules/gin/modules" "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_compile_options(${TARGET} PRIVATE -w)
target_link_libraries(${TARGET} PRIVATE circuit_forge_juce)
