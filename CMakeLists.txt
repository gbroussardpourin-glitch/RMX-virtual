cmake_minimum_required(VERSION 3.22)
project(RMXVirtual VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(RMXVirtual
    COMPANY_NAME "Independent Audio Tools"
    BUNDLE_ID com.independentaudiotools.rmxvirtual
    PLUGIN_MANUFACTURER_CODE IAT
    PLUGIN_CODE RmxV
    FORMATS AU VST3
    PRODUCT_NAME "RMX Virtual"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(RMXVirtual)

target_sources(RMXVirtual PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(RMXVirtual PRIVATE cxx_std_17)
target_compile_definitions(RMXVirtual PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(RMXVirtual PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
