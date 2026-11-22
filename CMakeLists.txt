cmake_minimum_required(VERSION 3.22)

project(StukjeNocturn VERSION 1.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/JUCE)

juce_add_plugin(StukjeNocturn
    COMPANY_NAME "Stukje"
    COMPANY_WEBSITE ""
    ICON_BIG Resources/icon.png
    PLUGIN_MANUFACTURER_CODE Stkj
    PLUGIN_CODE StNc
    FORMATS VST3 Standalone
    PRODUCT_NAME "Stukje NOCTURN"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Instrument Synth)

juce_add_binary_data(StukjeNocturnData SOURCES
    Resources/Fonts/Inter-Light.ttf
    Resources/Fonts/Inter-Regular.ttf
    Resources/Fonts/Inter-Medium.ttf
    Resources/Fonts/Inter-SemiBold.ttf)

set(ENGINE_SOURCES
    Source/SynthEngine.cpp
    Source/FactoryPresets.cpp)

target_sources(StukjeNocturn PRIVATE
    ${ENGINE_SOURCES}
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/PresetManager.cpp
    Source/ui/PatchBay.cpp)

target_include_directories(StukjeNocturn PRIVATE Source)

target_compile_definitions(StukjeNocturn PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(StukjeNocturn
    PRIVATE
        StukjeNocturnData
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Offline render test: renders every factory preset and checks levels.
option(MS_BUILD_TESTS "Build the offline preset render test" ON)
if(MS_BUILD_TESTS)
    juce_add_console_app(MsRenderTest PRODUCT_NAME "MsRenderTest")
    target_sources(MsRenderTest PRIVATE ${ENGINE_SOURCES} tools/RenderTest.cpp)
    target_include_directories(MsRenderTest PRIVATE Source)
    target_compile_definitions(MsRenderTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
    target_link_libraries(MsRenderTest PRIVATE
        juce::juce_audio_processors juce::juce_audio_formats juce::juce_dsp
        juce::juce_recommended_config_flags)
endif()

# Offscreen UI snapshot (renders the editor to a PNG without opening a window).
if(MS_BUILD_TESTS)
    juce_add_console_app(MsSnapshot PRODUCT_NAME "MsSnapshot")
    target_sources(MsSnapshot PRIVATE ${ENGINE_SOURCES}
        Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/PresetManager.cpp Source/ui/PatchBay.cpp
        tools/Snapshot.cpp)
    target_include_directories(MsSnapshot PRIVATE Source)
    target_compile_definitions(MsSnapshot PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JucePlugin_Name="Stukje NOCTURN")
    target_link_libraries(MsSnapshot PRIVATE StukjeNocturnData
        juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
endif()

# Loads the built VST3 like a DAW would: instantiate, process audio + MIDI, save/restore state.
if(MS_BUILD_TESTS)
    juce_add_console_app(MsHostTest PRODUCT_NAME "MsHostTest")
    target_sources(MsHostTest PRIVATE tools/HostTest.cpp)
    target_compile_definitions(MsHostTest PRIVATE JUCE_PLUGINHOST_VST3=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
    target_link_libraries(MsHostTest PRIVATE juce::juce_audio_processors juce::juce_recommended_config_flags)
endif()
