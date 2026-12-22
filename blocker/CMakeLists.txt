add_library(blocker SHARED dllmain.cpp)
target_link_libraries(blocker PRIVATE minhook)
target_include_directories(blocker PRIVATE ${minhook_SOURCE_DIR}/include)