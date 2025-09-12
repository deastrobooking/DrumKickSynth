# Overview

This is a VST 3 plugin project for a kick drum synthesizer built using the Steinberg VST 3 SDK. The project creates a simple headless audio plugin that generates kick drum sounds without any graphical user interface. It's structured as a CMake-based C++ project that compiles into a VST 3 plugin compatible with digital audio workstations.

# User Preferences

Preferred communication style: Simple, everyday language.

# System Architecture

## Build System
The project uses CMake as its build system with a minimum version requirement of 3.14.0. The main CMakeLists.txt configures the project to build against the VST 3 SDK, with VSTGUI explicitly disabled for a headless implementation. The build system supports cross-platform compilation with specific configurations for macOS, Windows, and Linux.

## VST 3 SDK Integration
The architecture is built on top of the Steinberg VST 3 SDK (version 3.7.7), which provides the core plugin interfaces and implementation helpers. The SDK is included as a subdirectory and linked statically to the main plugin. The plugin follows the standard VST 3 architecture pattern with separate processor and controller components.

## Plugin Architecture
The kick drum synthesizer follows the VST 3 plugin pattern with three main components:
- **Processor** (`kickdrumprocessor.cpp/h`) - Handles audio processing and synthesis
- **Controller** (`kickdrumcontroller.cpp/h`) - Manages parameters and UI communication
- **Entry Point** (`kickdrumentry.cpp`) - Plugin factory and registration

The plugin uses unique class IDs defined in `kickdrumcids.h` and version information in `version.h` for proper VST 3 host recognition.

## Audio Processing Design
The synthesizer is designed as a headless audio processor, meaning it focuses purely on sound generation without any graphical interface. This approach prioritizes performance and compatibility across different host environments. The processor component handles the actual kick drum synthesis algorithms and audio buffer processing.

## Platform Configuration
The build system includes platform-specific configurations:
- macOS deployment target set to 10.13 for broad compatibility
- Bundle identifier configuration for macOS (`io.github.kickdrum.vst3plugin.kickdrum`)
- Cross-platform linking against the VST 3 SDK libraries
- Release build optimization enabled by default

# External Dependencies

## Steinberg VST 3 SDK
The primary external dependency is the Steinberg VST 3 SDK, which provides:
- Core plugin interfaces and base classes
- Platform abstraction layer
- Plugin hosting utilities
- Cross-platform build system integration

The SDK is included as a git submodule in the `vst3sdk` directory and contains multiple components including pluginterfaces, base libraries, and public SDK helpers.

## Build Tools
The project requires:
- CMake 3.14.0 or higher for build configuration
- C++14 compatible compiler (Clang, GCC, or MSVC)
- Platform-specific development tools (Xcode on macOS, Visual Studio on Windows)

## Licensing
The project operates under the VST 3 SDK licensing terms, which allows for both proprietary and GPL v3 licensing options depending on the use case. Commercial distribution requires signing the Steinberg VST 3 License Agreement.