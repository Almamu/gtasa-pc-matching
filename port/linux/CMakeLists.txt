# The Linux port's build (i386, gcc or clang with -m32): a separate effort from the matching build and the IDE
# solutions (docs/linux-port.md). src/ is shared with the matching build, which compiles it with cl 13 and VC6 and
# holds both exes to their sha256, so nothing here changes what that build sees: the port's switch is PLATFORM_LINUX,
# given only here, and its Win32/DirectX stand-in headers (include/) are only in this build's search path.
#
# Today it's the skeleton: it compiles every unit of src/ that isn't a platform unit (platform-units.cmake) into
# object libraries, with the port's platform/ code, and links nothing (no renderer, audio device or window yet).
#   cmake -S port/linux -B build/linux -DCMAKE_BUILD_TYPE=RelWithDebInfo
#   cmake --build build/linux -- -k                  (gtasa_game, gtasa_renderware, gtasa_platform)
#   python3 port/linux/tools/compile-report.py build/linux   (every unit, platform units included)
cmake_minimum_required(VERSION 3.16)
project(gtasa-linux C CXX)

get_filename_component(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# RenderWare 3.6's public headers (rwcore.h, rpworld.h ...): the SDK's, as the matching build uses. They're the
# d3d9 ones until the port has its GL platform's (docs/linux-port.md#renderer)
set(GTASA_RW_INCLUDE "${ROOT}/deps/rw36/RW36/Graphics/rwsdk/include/d3d9" CACHE PATH "RenderWare 3.6 SDK headers")
if(NOT EXISTS "${GTASA_RW_INCLUDE}/rwcore.h")
  message(FATAL_ERROR "No rwcore.h in GTASA_RW_INCLUDE (${GTASA_RW_INCLUDE}): fetch deps/ (tools/fetch-deps.py) or set it")
endif()

# Ogg Vorbis for AEVorbisDecoder and the stream thread: the system's (i386) libvorbisfile
find_package(PkgConfig)
if(PKG_CONFIG_FOUND)
  pkg_check_modules(VORBISFILE IMPORTED_TARGET vorbisfile)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/platform-units.cmake)

file(GLOB_RECURSE GAME_SOURCES RELATIVE ${ROOT} CONFIGURE_DEPENDS ${ROOT}/src/Game/*.cpp ${ROOT}/src/Game/*.c)
file(GLOB_RECURSE RW_SOURCES RELATIVE ${ROOT} CONFIGURE_DEPENDS ${ROOT}/src/RenderWare/*.c)
set(SURVEY_SOURCES)
foreach(list GAME_SOURCES RW_SOURCES)
  set(kept)
  foreach(source ${${list}})
    list(FIND GTASA_PLATFORM_UNITS ${source} index)
    if(index EQUAL -1)
      list(APPEND kept ${ROOT}/${source})
    else()
      list(APPEND SURVEY_SOURCES ${ROOT}/${source})
    endif()
  endforeach()
  set(${list} ${kept})
endforeach()

set(PORT_INCLUDE ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(gtasa_port_flags INTERFACE)
target_compile_definitions(gtasa_port_flags INTERFACE PLATFORM_LINUX NONMATCHING NOASM)
target_compile_options(gtasa_port_flags INTERFACE
  -m32 -msse2 -mfpmath=sse -fno-strict-aliasing
  # the stand-ins go ahead of the system's, and the compat header ahead of everything
  "SHELL:-isystem ${PORT_INCLUDE}" "SHELL:-include ${PORT_INCLUDE}/gtasa_linux_compat.h"
  # cl 13's C++ is C++98's (a definition may leave out its declaration's throw(), as AnimBlendClumpData's does)
  $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++98 -fno-exceptions -fno-rtti>
  $<$<COMPILE_LANGUAGE:C>:-std=gnu99>
  # MSVC takes narrowing in braces (skeleton.cpp's key tables, clouds.cpp's RwRGBA, garages.cpp's case -2)
  $<$<COMPILE_LANGUAGE:CXX>:-Wno-narrowing>)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  # cl 13 parses a template's body at its instantiation: TaskSeekEntity.h names CPedGroups and CTaskSimpleStandStill
  # before any header declares them (docs/linux-port.md#c-dialect)
  target_compile_options(gtasa_port_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-fdelayed-template-parsing>)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  # gcc 14 and later can make that a warning, -Wtemplate-body (an earlier gcc refuses those units)
  if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 14)
    target_compile_options(gtasa_port_flags INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-Wno-template-body>)
  endif()
endif()
# printf of a string variable (PedAttractor.cpp, PedIntelligence.cpp) is the game's text; distributions that harden
# with -Werror=format-security would refuse it
target_compile_options(gtasa_port_flags INTERFACE -Wno-format-security)
target_include_directories(gtasa_port_flags INTERFACE ${ROOT}/src)
target_include_directories(gtasa_port_flags SYSTEM INTERFACE ${GTASA_RW_INCLUDE})
target_link_options(gtasa_port_flags INTERFACE -m32)
if(VORBISFILE_FOUND)
  target_link_libraries(gtasa_port_flags INTERFACE PkgConfig::VORBISFILE)
endif()

# cl looks for a quoted include in the folders of every file open, RenderWare's rpplugin.h among them: here it's the
# source's own folder
function(gtasa_quote_folders)
  foreach(source ${ARGN})
    get_filename_component(folder ${source} DIRECTORY)
    set_property(SOURCE ${source} APPEND PROPERTY COMPILE_OPTIONS "-iquote${folder}")
  endforeach()
endfunction()
gtasa_quote_folders(${GAME_SOURCES} ${RW_SOURCES} ${SURVEY_SOURCES})

# the game's C++ is char-unsigned (build.py's /J) and gets the precompiled header's text forced in, as cl's /FI
set(GAME_CXX_OPTIONS -funsigned-char -include ${ROOT}/src/Game/precompiled.h)
foreach(source ${GAME_SOURCES} ${SURVEY_SOURCES})
  if(source MATCHES "/src/Game/")
    if(source MATCHES "\\.cpp$")
      set_property(SOURCE ${source} APPEND PROPERTY COMPILE_OPTIONS ${GAME_CXX_OPTIONS})
    else()
      set_property(SOURCE ${source} APPEND PROPERTY COMPILE_OPTIONS -funsigned-char)
    endif()
  endif()
endforeach()

add_library(gtasa_game OBJECT ${GAME_SOURCES})
target_link_libraries(gtasa_game PRIVATE gtasa_port_flags)
add_library(gtasa_renderware OBJECT ${RW_SOURCES})
target_link_libraries(gtasa_renderware PRIVATE gtasa_port_flags)

add_library(gtasa_platform OBJECT platform/win32.cpp platform/crt.c)
target_link_libraries(gtasa_platform PRIVATE gtasa_port_flags)

# the platform units, compiled as they are: not built by default, there for compile-report.py's count
add_library(gtasa_survey OBJECT EXCLUDE_FROM_ALL ${SURVEY_SOURCES})
target_link_libraries(gtasa_survey PRIVATE gtasa_port_flags)
