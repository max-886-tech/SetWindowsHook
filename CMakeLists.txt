cmake_minimum_required(VERSION 3.20)
project(SetWindowsHookExBlocker LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
include(FetchContent)
FetchContent_Declare(minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG master)
FetchContent_MakeAvailable(minhook)
add_subdirectory(blocker)
add_subdirectory(injector)