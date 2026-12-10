#cmake_minimum_required(VERSION 3.21)
#project(wxwhisper_test)

set(CMAKE_POLICY_DEFAULT_CMP0077 new)
set(CMAKE_POLICY_WARNING_CMP0126 new)
  
include(CTest)

enable_testing()

CPMAddPackage(Catch2
    VERSION 3.15.3
    GITHUB_REPOSITORY catchorg/Catch2
    OPTIONS
    "CATCH_INSTALL_DOCS Off"
    "CATCH_INSTALL_EXTRAS Off"
    #"DO_NOT_USE_WMAIN On"
    #"CATCH_ENABLE_REPRODUCIBLE_BUILD Off"
)

set(TEST_SRCS unittest.cpp)

add_executable(unittest ${TEST_SRCS})
target_link_libraries(unittest PRIVATE Catch2::Catch2WithMain)
target_include_directories(unittest PRIVATE ../src)

add_test(NAME unittest COMMAND unittest)
