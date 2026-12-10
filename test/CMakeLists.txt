cmake_minimum_required(VERSION 3.21)
project(wxwhisper_test)

set(CMAKE_POLICY_DEFAULT_CMP0077 new)
set(CMAKE_POLICY_WARNING_CMP0126 new)
  
#enable_testing()

set(TEST_SRCS unittest.cpp)

add_executable(unittest ${TEST_SRCS})
target_link_libraries(unittest Catch2::Catch2WithMain)
target_include_directories(unittest PRIVATE ../src)

add_test(NAME unittest COMMAND unittest)
