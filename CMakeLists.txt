cmake_minimum_required(VERSION 3.22)
project(GHOSTBUS_EQ VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(GHOSTBUS_EQ
    COMPANY_NAME "GHOSTBUS"
    BUNDLE_ID "com.ghostbus.eq"
    PLUGIN_MANUFACTURER_CODE GHBS
    PLUGIN_CODE GBEQ
    FORMATS VST3 Standalone
    PRODUCT_NAME "GHOSTBUS EQ"
    DESCRIPTION "Eight-band parametric equalizer with spectrum analysis"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx EQ)

juce_generate_juce_header(GHOSTBUS_EQ)
target_sources(GHOSTBUS_EQ PRIVATE
    Source/PluginProcessor.cpp Source/PluginEditor.cpp
    Source/EQBand.cpp Source/EQGraph.cpp
    Source/SpectrumAnalyzer.cpp Source/PresetManager.cpp)
target_include_directories(GHOSTBUS_EQ PRIVATE Source)
target_compile_definitions(GHOSTBUS_EQ PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(GHOSTBUS_EQ PRIVATE
    juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)

# JUCE provides GHOSTBUS_EQ_Standalone as the actual application target.
# This named convenience target makes the GUI preview easy to build directly.
add_custom_target(GHOSTBUS_EQ_Preview DEPENDS GHOSTBUS_EQ_Standalone)
