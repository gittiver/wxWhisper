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

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

option(WXWHISPER_ENABLE_TESTS "enable testing" ON)

# add tartan lamas expected library
CPMAddPackage(expected
  VERSION 1.3.1
  GITHUB_REPOSITORY TartanLlama/expected
  OPTIONS
  "EXPECTED_BUILD_TESTS Off"
)

find_package(wxWidgets CONFIG REQUIRED)

# lib
add_library(${PROJECT_NAME}
  src/dummy.cpp
)
target_include_directories(
        ${PROJECT_NAME}
        PUBLIC ${CMAKE_SOURCE_DIR}/src
        PRIVATE tbd)
target_link_libraries(${PROJECT_NAME} PRIVATE wx::core wx::base)
target_link_libraries(${PROJECT_NAME} PUBLIC tl::expected)
target_link_directories(${PROJECT_NAME} PUBLIC tbd)
target_compile_options(${PROJECT_NAME} PUBLIC /Wall)

add_executable(wxWhisper "src/wx_whisper_main.cpp")
target_link_libraries(wxWhisper
        PRIVATE
        ${PROJECT_NAME}
)
Target_include_directories(wxWhisper PRIVATE ${expected_SOURCE_DIR}/include)
target_link_directories(wxWhisper PRIVATE tbd)

include(CTest)
if(${CROW_AUTH_ENABLE_TESTS})

  enable_testing()

  CPMAddPackage(Catch2
    VERSION 3.15.2
    GITHUB_REPOSITORY catchorg/Catch2
    OPTIONS
    "CATCH_INSTALL_DOCS Off"
    "CATCH_INSTALL_EXTRAS Off"
    "CATCH_ENABLE_REPRODUCIBLE_BUILD Off"
  )
  add_subdirectory(test)

endif()
