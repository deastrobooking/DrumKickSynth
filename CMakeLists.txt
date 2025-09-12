cmake_minimum_required(VERSION 3.14.0)

set(CMAKE_OSX_DEPLOYMENT_TARGET 10.13 CACHE STRING "")

set(vst3sdk_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vst3sdk)
if(NOT vst3sdk_SOURCE_DIR)
    message(FATAL_ERROR "Path to VST3 SDK is empty!")
endif()

project(KickDrumSynth
    VERSION 1.0.0.0 
    DESCRIPTION "Simple Kick Drum Synthesizer VST3"
)

# Disable VSTGUI (GUI components) for headless build
set(SMTG_ADD_VSTGUI OFF CACHE BOOL "Disable VSTGUI")

add_subdirectory(${vst3sdk_SOURCE_DIR} ${PROJECT_BINARY_DIR}/vst3sdk)
smtg_enable_vst3_sdk()

smtg_add_vst3plugin(KickDrumSynth
    source/version.h
    source/kickdrumcids.h
    source/kickdrumprocessor.h
    source/kickdrumprocessor.cpp
    source/kickdrumcontroller.h
    source/kickdrumcontroller.cpp
    source/kickdrumentry.cpp
)

# Disable GUI for this simple version
# smtg_target_add_plugin_resources(KickDrumSynth
#     RESOURCES
#         resource/kickdrum.uidesc
# )

target_link_libraries(KickDrumSynth
    PRIVATE
        sdk
)

smtg_target_configure_version_file(KickDrumSynth)

if(SMTG_MAC)
    smtg_target_set_bundle(KickDrumSynth
        BUNDLE_IDENTIFIER io.github.kickdrum.vst3plugin.kickdrum
        COMPANY_NAME "KickDrum Synth"
    )
elseif(SMTG_WIN)
    target_sources(KickDrumSynth PRIVATE 
        resource/win32resource.rc
    )
endif(SMTG_MAC)