#Variables
#-----------------------------------------------------------------------------------------
set(PROJ_NAME omnia-framework)
set(MAJOR_VER 0)
set(MINOR_VER 5)
#-----------------------------------------------------------------------------------------

#Setup
#-----------------------------------------------------------------------------------------
set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_C_COMPILER "clang")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.28)
project(${PROJ_NAME} LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)
file(STRINGS "./other/build.nr" BUILD_NUMBER)
#-----------------------------------------------------------------------------------------

message(STATUS "Building ${PROJ_NAME} ${MAJOR_VER}.${MINOR_VER}.${BUILD_NUMBER}")
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	message(STATUS "Debug Configuration")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
	message(STATUS "Release Configuration")
endif()

#Sources
#-----------------------------------------------------------------------------------------
list(APPEND INCLUDE_DIRS
	${CMAKE_CURRENT_LIST_DIR}/src
	${CMAKE_CURRENT_LIST_DIR}/src/ostd
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/nlohmann
)
list(APPEND OSTD_SOURCE_FILES
	# MidiFile
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/Binasc.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/MidiEvent.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/MidiEventList.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/MidiFile.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/MidiMessage.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/vendor/midifile/Options.cpp

	# data
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/data/Object.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/data/Color.cpp

	# io
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Console.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Errors.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/File.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/FileSystem.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Json.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Keyboard.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Logger.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Midi.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/OutputHandlers.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Serial.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Memory.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/io/Stylesheet.cpp

	# math
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/math/ShuntingYard.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/math/Random.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/math/SineWave.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/math/Spline.cpp

	# string
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/string/String.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/string/TextStyleParser.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/string/utf8.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/string/TextBuffer.cpp

	# utils
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/Date.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/Logic.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/Hash.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/PathFinder.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/QuadTree.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/Signals.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ostd/utils/Time.cpp
)
list(APPEND OSND_SOURCE_FILES
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/vendor/dr_mp3_impl.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/audio/AudioClip.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/audio/AudioPlayer.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/resources/UprightPianoKWSF.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/midi/MidiSynth.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/osnd/midi/MidiInput.cpp
)
list(APPEND OGFX_SOURCE_FILES
	# gui
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/RawTextInput.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/Window.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/WindowOutputHandler.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/WidgetManager.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/ContextMenu.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/MenuBar.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/NativeMenu.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/ToolBar.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/FocusManager.cpp

	# gui/widgets
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Widget.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Containers.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/LayoutContainers.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Label.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/RootWidget.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/CheckBox.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Scrollbar.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Button.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/RadioButton.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/ProgressBar.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Slider.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/ComboBox.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/TreeView.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/DetailList.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/LineGraph.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/PianoRollStyle.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/PianoRoll.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/Text.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/ColorPicker.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/ColorPickerSkins.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/PixelCanvas.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/TextConsoleCanvas.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/SubWindow.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/HexEditor.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/widgets/RichTextView.cpp

	# render
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/BasicRenderer.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/PixelRenderer.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/FontGlyphAtlas.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/RenderContext.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/RenderTarget.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/Shader.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/PixelFont.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/render/PostEffects.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/resources/EmbeddedShaders.cpp

	# resources
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/resources/Image.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/resources/UbuntuTTF.cpp

	# utils
	${CMAKE_CURRENT_LIST_DIR}/src/ogfx/utils/Animation.cpp
)
if (APPLE)
	# Objective-C++ bridge for the native macOS global menu backend (NativeMenu.hpp) - compiled
	# with ARC so CocoaMenuBackend.mm can use modern Cocoa ownership without manual retain/release.
	list(APPEND OGFX_SOURCE_FILES
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/macos/CocoaMenuBackend.mm
	)
	set_source_files_properties(${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/macos/CocoaMenuBackend.mm PROPERTIES COMPILE_FLAGS "-fobjc-arc")
endif ()
if (UNIX AND NOT APPLE)
	# Native Plasma global-menu backend (NativeMenu.hpp): DBusMenu over raw libdbus-1, associated
	# with the window via the X11 AppMenu registrar or (Wayland) KWin's org_kde_kwin_appmenu
	# protocol extension - see src/ogfx/gui/menu/linux/.
	list(APPEND OGFX_SOURCE_FILES
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/NativeWindowHandle.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/linux/DBusMenuServer.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/linux/X11AppMenuRegistrar.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/linux/WaylandAppMenuBinder.cpp
		${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/linux/PlasmaMenuBackend.cpp
	)

	# appmenu.xml (vendored from Qt6's wayland protocols, LGPL-2.1-or-later, matching its own
	# license header - standard practice for Wayland protocol consumers) -> client bindings,
	# generated at build time into the binary dir rather than committing generated code.
	set(APPMENU_PROTOCOL_XML ${CMAKE_CURRENT_LIST_DIR}/src/ogfx/gui/menu/linux/protocols/appmenu.xml)
	set(APPMENU_GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
	set(APPMENU_GENERATED_HEADER ${APPMENU_GENERATED_DIR}/appmenu-client-protocol.h)
	set(APPMENU_GENERATED_CODE ${APPMENU_GENERATED_DIR}/appmenu-client-protocol.c)
	find_program(WAYLAND_SCANNER_EXECUTABLE wayland-scanner REQUIRED)
	file(MAKE_DIRECTORY ${APPMENU_GENERATED_DIR})
	add_custom_command(
		OUTPUT ${APPMENU_GENERATED_HEADER}
		COMMAND ${WAYLAND_SCANNER_EXECUTABLE} client-header ${APPMENU_PROTOCOL_XML} ${APPMENU_GENERATED_HEADER}
		DEPENDS ${APPMENU_PROTOCOL_XML}
	)
	add_custom_command(
		OUTPUT ${APPMENU_GENERATED_CODE}
		COMMAND ${WAYLAND_SCANNER_EXECUTABLE} private-code ${APPMENU_PROTOCOL_XML} ${APPMENU_GENERATED_CODE}
		DEPENDS ${APPMENU_PROTOCOL_XML}
	)
	list(APPEND OGFX_SOURCE_FILES ${APPMENU_GENERATED_CODE} ${APPMENU_GENERATED_HEADER})
	set_source_files_properties(${APPMENU_GENERATED_HEADER} PROPERTIES GENERATED TRUE)
	set_source_files_properties(${APPMENU_GENERATED_CODE} PROPERTIES GENERATED TRUE)
endif ()
list(APPEND TEST_SOURCE_FILES
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/GraphicsWindowTest.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/GuiTest.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/BlurExample.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/LayoutExample.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/test/MidiEditorTest.cpp
	${CMAKE_CURRENT_LIST_DIR}/src/test/PianoRollEditor.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/TextBufferUnitTest.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/LogFileOutputHandlerTest.cpp
	# ${CMAKE_CURRENT_LIST_DIR}/src/test/ObjectSignalExamples.cpp
)
#-----------------------------------------------------------------------------------------

#Targets
#-----------------------------------------------------------------------------------------
set(OMNIA_STD_LIB ostd)
set(OMNIA_SND_LIB osnd)
set(OMNIA_GFX_LIB ogfx)
set(TEST_TARGET ostd_test)
add_library(${OMNIA_STD_LIB} SHARED ${OSTD_SOURCE_FILES})
add_library(${OMNIA_SND_LIB} SHARED ${OSND_SOURCE_FILES})
add_library(${OMNIA_GFX_LIB} SHARED ${OGFX_SOURCE_FILES})
add_executable(${TEST_TARGET} ${TEST_SOURCE_FILES})

# Regenerates src/ogfx/resources/EmbeddedShaders.* from other/shaders/*.frag.hlsl. Not part of the
# normal build: the generated files are committed. Defaults to the tools ./build shaders sets up
# in tools/ (scripts/setup-shader-tools.sh), so run that once first; ./build shaders is the usual
# way to regenerate them anyway.
if (WIN32)
	set(OGFX_TOOLS_SHADERCROSS ${CMAKE_CURRENT_LIST_DIR}/tools/shadercross/bin/shadercross.exe)
	set(OGFX_TOOLS_DXC_LIB_DIR ${CMAKE_CURRENT_LIST_DIR}/tools/dxc/bin/x64)
else()
	set(OGFX_TOOLS_SHADERCROSS ${CMAKE_CURRENT_LIST_DIR}/tools/shadercross/bin/shadercross)
	set(OGFX_TOOLS_DXC_LIB_DIR ${CMAKE_CURRENT_LIST_DIR}/tools/dxc/lib)
endif()
set(SHADERCROSS ${OGFX_TOOLS_SHADERCROSS} CACHE FILEPATH "SDL_shadercross CLI used by the ogfx_shaders target")
set(DXC_LIB_DIR ${OGFX_TOOLS_DXC_LIB_DIR} CACHE PATH "Directory with libdxcompiler/libdxil for DXIL output (empty: whatever shadercross finds)")
option(NO_DXIL "Leave DXIL out of the shaders built by the ogfx_shaders target" OFF)
set(OGFX_SHADERS_ARGS --shadercross ${SHADERCROSS})
if (DXC_LIB_DIR)
	list(APPEND OGFX_SHADERS_ARGS --dxc-lib-dir ${DXC_LIB_DIR})
endif()
if (NO_DXIL)
	list(APPEND OGFX_SHADERS_ARGS --no-dxil)
endif()
add_custom_target(ogfx_shaders
	COMMAND python3 ${CMAKE_CURRENT_LIST_DIR}/scripts/build_shaders.py ${OGFX_SHADERS_ARGS}
	WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
	COMMENT "Compiling built-in shaders with SDL_shadercross"
	VERBATIM
)

target_compile_definitions(${OMNIA_STD_LIB} PUBLIC BUILD_CONFIG="${CMAKE_BUILD_TYPE}" BUILD_NR=${BUILD_NUMBER} MAJ_V=${MAJOR_VER} MIN_V=${MINOR_VER} VERSION_STR="${MAJOR_VER}.${MINOR_VER}.${BUILD_NUMBER}")
target_compile_definitions(${OMNIA_SND_LIB} PUBLIC BUILD_CONFIG="${CMAKE_BUILD_TYPE}" BUILD_NR=${BUILD_NUMBER} MAJ_V=${MAJOR_VER} MIN_V=${MINOR_VER} VERSION_STR="${MAJOR_VER}.${MINOR_VER}.${BUILD_NUMBER}")
target_compile_definitions(${OMNIA_GFX_LIB} PUBLIC BUILD_CONFIG="${CMAKE_BUILD_TYPE}" BUILD_NR=${BUILD_NUMBER} MAJ_V=${MAJOR_VER} MIN_V=${MINOR_VER} VERSION_STR="${MAJOR_VER}.${MINOR_VER}.${BUILD_NUMBER}")
target_include_directories(${OMNIA_STD_LIB} PUBLIC ${INCLUDE_DIRS})
target_include_directories(${OMNIA_SND_LIB} PUBLIC ${INCLUDE_DIRS})
target_include_directories(${OMNIA_GFX_LIB} PUBLIC ${INCLUDE_DIRS})
target_include_directories(${TEST_TARGET} PUBLIC ${INCLUDE_DIRS})

# Render targets + live blur demo (src/test/BlurExample.cpp), built next to the test target.
set(BLUR_EXAMPLE_TARGET blur_example)
add_executable(${BLUR_EXAMPLE_TARGET} ${CMAKE_CURRENT_LIST_DIR}/src/test/BlurExample.cpp)
target_include_directories(${BLUR_EXAMPLE_TARGET} PUBLIC ${INCLUDE_DIRS})

# Text console demo (src/test/ConsoleExample.cpp): TextConsoleCanvas + CRT and bloom effects.
set(CONSOLE_EXAMPLE_TARGET console_example)
add_executable(${CONSOLE_EXAMPLE_TARGET} ${CMAKE_CURRENT_LIST_DIR}/src/test/ConsoleExample.cpp)
target_include_directories(${CONSOLE_EXAMPLE_TARGET} PUBLIC ${INCLUDE_DIRS})

# Floating SubWindows + message boxes demo (src/test/SubWindowExample.cpp).
set(SUBWINDOW_EXAMPLE_TARGET subwindow_example)
add_executable(${SUBWINDOW_EXAMPLE_TARGET} ${CMAKE_CURRENT_LIST_DIR}/src/test/SubWindowExample.cpp)
target_include_directories(${SUBWINDOW_EXAMPLE_TARGET} PUBLIC ${INCLUDE_DIRS})

# HexEditor demo (src/test/HexEditorExample.cpp): a fake machine's RAM in the hex editor.
set(HEXEDITOR_EXAMPLE_TARGET hexeditor_example)
add_executable(${HEXEDITOR_EXAMPLE_TARGET} ${CMAKE_CURRENT_LIST_DIR}/src/test/HexEditorExample.cpp)
target_include_directories(${HEXEDITOR_EXAMPLE_TARGET} PUBLIC ${INCLUDE_DIRS})

set(OMNIA_TARGETS ${OMNIA_STD_LIB} ${OMNIA_SND_LIB} ${OMNIA_GFX_LIB} ${TEST_TARGET})
option(OMNIA_ASAN "Build Debug with AddressSanitizer" OFF)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
	foreach(t IN LISTS OMNIA_TARGETS)
		target_compile_options(${t} PRIVATE -Wall -Wno-reorder-ctor -ggdb -O0)
		if(OMNIA_ASAN)
			target_compile_options(${t} PRIVATE -fsanitize=address)
			target_link_options(${t} PRIVATE -fsanitize=address)
		endif()
	endforeach()
	target_compile_definitions(${OMNIA_STD_LIB} PUBLIC OX_DEBUG_BUILD)
	target_compile_definitions(${OMNIA_GFX_LIB} PUBLIC OX_DEBUG_BUILD)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
	foreach(t IN LISTS OMNIA_TARGETS)
		target_compile_options(${t} PRIVATE -Wall -Wno-reorder-ctor -O3)
	endforeach()
	target_compile_definitions(${OMNIA_STD_LIB} PUBLIC OX_RELEASE_BUILD)
	target_compile_definitions(${OMNIA_GFX_LIB} PUBLIC OX_RELEASE_BUILD)
endif()
#-----------------------------------------------------------------------------------------

#Linking
#-----------------------------------------------------------------------------------------
if (WIN32)
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC mingw32)
	target_link_libraries(${OMNIA_STD_LIB} PUBLIC mingw32)
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC SDL3 SDL3_ttf SDL3_image)
	target_link_libraries(${OMNIA_SND_LIB} PUBLIC SDL3)
endif (WIN32)

option(PROJ_SYSTEM_FLUIDSYNTH "Prefer the system FluidSynth" ON)

set(_fluid_found FALSE)

if(PROJ_SYSTEM_FLUIDSYNTH)
    # 1) CMake config package (most distros ship FluidSynthConfig.cmake now)
    find_package(FluidSynth 2.2 CONFIG QUIET)
    if(TARGET FluidSynth::libfluidsynth)
        add_library(fluidsynth::fluidsynth ALIAS FluidSynth::libfluidsynth)
        set(_fluid_found TRUE)
        message(STATUS "FluidSynth: system (CMake config) ${FluidSynth_VERSION}")
    else()
        # 2) pkg-config fallback
        find_package(PkgConfig QUIET)
        if(PKG_CONFIG_FOUND)
            pkg_check_modules(FLUIDSYNTH_PC QUIET IMPORTED_TARGET fluidsynth>=2.2)
            if(FLUIDSYNTH_PC_FOUND)
                add_library(fluidsynth::fluidsynth ALIAS PkgConfig::FLUIDSYNTH_PC)
                set(_fluid_found TRUE)
                message(STATUS "FluidSynth: system (pkg-config) ${FLUIDSYNTH_PC_VERSION}")
            endif()
        endif()
    endif()
endif()

if(NOT _fluid_found)
    message(STATUS "FluidSynth: building bundled static copy")
    include(FetchContent)

    block()   # keep all these variables out of the parent scope (CMake 3.25+)
        set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)   # let plain set() override option()
        set(BUILD_SHARED_LIBS OFF)

        set(osal "cpp11")                       # no glib

        # We render into our own SDL3 stream: no audio/MIDI drivers at all
        foreach(opt
                alsa pulseaudio pipewire jack oss portaudio sdl3
                coreaudio coremidi dsound wasapi waveout winmidi
                opensles oboe midishare dart kai)
            set(enable-${opt} OFF)
        endforeach()

        # Things we don't need
        set(enable-aufile     OFF)   # file-rendering driver
        set(enable-libsndfile OFF)   # only needed for SF3 / file output
        set(enable-network    OFF)   # TCP shell server
        set(enable-ipv6       OFF)
        set(enable-ladspa     OFF)
        set(enable-dbus       OFF)
        set(enable-systemd    OFF)
        set(enable-readline   OFF)   # CLI line editing
        set(enable-openmp     OFF)   # avoid shipping libgomp
        set(enable-framework  OFF)   # macOS: plain static lib, not a .framework

        FetchContent_Declare(fluidsynth
            GIT_REPOSITORY https://github.com/FluidSynth/fluidsynth.git
            GIT_TAG        v2.6.1
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL               # only build what we link (CMake 3.28+)
        )
        FetchContent_MakeAvailable(fluidsynth)
    endblock()

    add_library(fluidsynth::fluidsynth ALIAS libfluidsynth)
endif()

target_link_libraries(${OMNIA_SND_LIB} PUBLIC fluidsynth::fluidsynth)

# RtMidi (live MIDI input: src/osnd/midi/MidiInput.cpp): the system's, or a bundled static copy.
option(PROJ_SYSTEM_RTMIDI "Prefer the system RtMidi" ON)

set(_rtmidi_found FALSE)

if(PROJ_SYSTEM_RTMIDI)
    find_package(PkgConfig QUIET)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(RTMIDI_PC QUIET IMPORTED_TARGET rtmidi>=4.0)
        if(RTMIDI_PC_FOUND)
            add_library(omnia_rtmidi ALIAS PkgConfig::RTMIDI_PC)
            set(_rtmidi_found TRUE)
            message(STATUS "RtMidi: system (pkg-config) ${RTMIDI_PC_VERSION}")
        endif()
    endif()
endif()

if(NOT _rtmidi_found)
    message(STATUS "RtMidi: building bundled static copy")
    include(FetchContent)

    block()
        set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)   # let plain set() override option()
        set(BUILD_SHARED_LIBS OFF)
        set(CMAKE_POSITION_INDEPENDENT_CODE ON) # linked into libosnd
        set(RTMIDI_BUILD_TESTING OFF)
        set(RTMIDI_API_JACK OFF)

        FetchContent_Declare(rtmidi
            GIT_REPOSITORY https://github.com/thestk/rtmidi.git
            GIT_TAG        6.0.0
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL
        )
        FetchContent_MakeAvailable(rtmidi)
    endblock()

    add_library(omnia_rtmidi ALIAS rtmidi)
endif()

# (PRIVATE: no public header includes RtMidi's)
target_link_libraries(${OMNIA_SND_LIB} PRIVATE omnia_rtmidi)

target_link_libraries(${OMNIA_SND_LIB} PUBLIC ${OMNIA_STD_LIB})
target_link_libraries(${OMNIA_GFX_LIB} PUBLIC ${OMNIA_STD_LIB})
target_link_libraries(${OMNIA_GFX_LIB} PUBLIC ${OMNIA_SND_LIB})
target_link_libraries(${TEST_TARGET} PUBLIC ${OMNIA_STD_LIB})
target_link_libraries(${TEST_TARGET} PUBLIC ${OMNIA_GFX_LIB})
target_link_libraries(${BLUR_EXAMPLE_TARGET} PUBLIC ${OMNIA_GFX_LIB})
target_link_libraries(${CONSOLE_EXAMPLE_TARGET} PUBLIC ${OMNIA_GFX_LIB})
target_link_libraries(${SUBWINDOW_EXAMPLE_TARGET} PUBLIC ${OMNIA_GFX_LIB})
target_link_libraries(${HEXEDITOR_EXAMPLE_TARGET} PUBLIC ${OMNIA_GFX_LIB})

if (APPLE)
	cmake_policy(SET CMP0167 OLD)
	find_package(Boost REQUIRED COMPONENTS regex)
	target_link_libraries(${OMNIA_STD_LIB} PUBLIC Boost::regex)
	find_package(PkgConfig REQUIRED)
	pkg_check_modules(SDL3 REQUIRED sdl3)
	pkg_check_modules(SDL3_IMAGE REQUIRED sdl3-image)
	pkg_check_modules(SDL3_TTF REQUIRED sdl3-ttf)
	target_include_directories(${OMNIA_GFX_LIB} PUBLIC
					${SDL3_INCLUDE_DIRS}
					${SDL3_IMAGE_INCLUDE_DIRS}
					${SDL3_TTF_INCLUDE_DIRS}
	)
	target_include_directories(${OMNIA_SND_LIB} PUBLIC ${SDL3_INCLUDE_DIRS})
	target_link_directories(${OMNIA_GFX_LIB} PUBLIC
					${SDL3_LIBRARY_DIRS}
					${SDL3_IMAGE_LIBRARY_DIRS}
					${SDL3_TTF_LIBRARY_DIRS}
	)
	target_link_directories(${OMNIA_SND_LIB} PUBLIC ${SDL3_LIBRARY_DIRS})
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC
					${SDL3_LIBRARIES}
					${SDL3_IMAGE_LIBRARIES}
					${SDL3_TTF_LIBRARIES}
	)
	target_link_libraries(${OMNIA_SND_LIB} PUBLIC ${SDL3_LIBRARIES})
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC "-framework Cocoa")
elseif (UNIX)
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-rpath,'$ORIGIN',-rpath,/usr/lib,-rpath,/usr/local/lib")
	target_link_libraries(${OMNIA_STD_LIB} PUBLIC tinfo boost_regex)
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC xcb xcb-randr)
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC SDL3 SDL3_ttf SDL3_image)
	target_link_libraries(${OMNIA_SND_LIB} PUBLIC SDL3)

	# dbus-1's headers live under a versioned subdirectory (#include <dbus/dbus.h> needs both
	# of these) - pkg-config is only used to resolve that non-obvious include path; linked by
	# plain name below like everything else in this branch.
	find_package(PkgConfig REQUIRED)
	pkg_check_modules(DBUS REQUIRED dbus-1)
	target_include_directories(${OMNIA_GFX_LIB} PUBLIC ${DBUS_INCLUDE_DIRS} ${APPMENU_GENERATED_DIR})
	target_link_libraries(${OMNIA_GFX_LIB} PUBLIC dbus-1 wayland-client)
endif ()
#-----------------------------------------------------------------------------------------
