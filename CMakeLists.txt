cmake_minimum_required(VERSION 3.22)
project(EchoVerb VERSION 1.0.0)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    message(FATAL_ERROR "JUCE is missing. The GitHub Actions workflow downloads it automatically.")
endif()
add_subdirectory(JUCE)

juce_add_plugin(EchoVerb
    COMPANY_NAME "Open Audio Tools"
    BUNDLE_ID "com.openaudiotools.echoverb"
    PLUGIN_MANUFACTURER_CODE OATl
    PLUGIN_CODE Echv
    FORMATS VST3
    PRODUCT_NAME "EchoVerb"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

target_sources(EchoVerb PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(EchoVerb PRIVATE cxx_std_17)
target_link_libraries(EchoVerb PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
target_compile_definitions(EchoVerb PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
