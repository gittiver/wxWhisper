cmake_minimum_required(VERSION 3.21)

if (POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif ()

if (POLICY CMP0126)
    cmake_policy(SET CMP0126 NEW)
endif ()

project(wx-whisper VERSION 0.0.1 LANGUAGES CXX)

enable_language(C)
enable_language(CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

# add tartan lamas expected library
#CPMAddPackage(expected
#  VERSION 1.3.1
#  GITHUB_REPOSITORY TartanLlama/expected
#  OPTIONS
#  "EXPECTED_BUILD_TESTS Off"
#)

option(WXWHISPER_INTERNAL_WHISPER_BUILD "build whisper.cpp internally" OFF)

if(${WXWHISPER_INTERNAL_WHISPER_BUILD})
CPMAddPackage(SDL
  GIT_TAG release-3.4.20
  GITHUB_REPOSITORY libsdl-org/SDL
)

CPMAddPackage(whisper_cpp
  VERSION 1.9.5
  GITHUB_REPOSITORY ggml-org/whisper.cpp
)
#CPMAddPackage(llama_cpp
#  VERSION 1.0.0
#  GITHUB_REPOSITORY ggml-org/llama.cpp
#)

endif()

find_package(wxWidgets REQUIRED)
include(${wxWidgets_USE_FILE})
#message("wxWidgets_DEFINITIONS=${wxWidgets_DEFINITIONS}")

# lib
add_library(${PROJECT_NAME}
        src/LlamaProcess.cpp
        src/LlamaProcess.hpp
        src/WhisperProcess.cpp
        src/WhisperProcess.hpp
        src/SettingsDialog.cpp
        src/SettingsDialog.hpp
        src/WhisperConfiguration.cpp
        src/WhisperConfiguration.hpp
)
target_include_directories(
        ${PROJECT_NAME}
        PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(${PROJECT_NAME} PUBLIC ${wxWidgets_LIBRARIES})

if(APPLE)
    # Set a custom plist file for the app bundle - needed for Mac OS Retina display
    add_executable(wxWhisper WIN32 MACOSX_BUNDLE src/WhisperApp.cpp)
    set_target_properties(wxWhisper PROPERTIES MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist)
else()
    # the WIN32 is needed for Windows in order for it to look for WinMain
    # instead of the main function. This is ignored on other systems,
    # so it works on all platforms
    add_executable(wxWhisper WIN32 src/WhisperApp.cpp main.exe.manifest)
endif()
target_link_libraries(wxWhisper
        PRIVATE
        ${PROJECT_NAME}
)
Target_include_directories(wxWhisper PRIVATE ${expected_SOURCE_DIR}/include)

option(WXWHISPER_ENABLE_TESTS "enable testing" ON)
if(${WXWHISPER_ENABLE_TESTS})
  include(CTest)

  enable_testing()

  CPMAddPackage(Catch2
    VERSION 3.16.1
    GITHUB_REPOSITORY catchorg/Catch2
    OPTIONS
    "CATCH_INSTALL_DOCS Off"
    "CATCH_INSTALL_EXTRAS Off"
    "CATCH_ENABLE_REPRODUCIBLE_BUILD Off"
  )
  add_subdirectory(test)

endif()
