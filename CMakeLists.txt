cmake_minimum_required(VERSION 3.14)
project(gd_mock_client_tui CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY "https://github.com/ArthurSonzogni/FTXUI.git"
  GIT_TAG        "v5.0.0"
)
FetchContent_MakeAvailable(ftxui)

add_executable(gd_client src/main.cpp)

target_link_libraries(gd_client
  PRIVATE winhttp
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)
