cmake_minimum_required(VERSION 3.14)
project(Reed_Solomon CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Grab all .cpp and .h files in src/ automatically
file(GLOB_RECURSE ALL_SRC_FILES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

# 2. Separate main.cpp from the rest of the source files
set(LIB_SOURCES ${ALL_SRC_FILES})
list(REMOVE_ITEM LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

# 3. Build the core library (works even if LIB_SOURCES only has headers initially)
add_library(my_core_lib ${LIB_SOURCES})
target_include_directories(my_core_lib PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
target_compile_options(my_core_lib PUBLIC -g)

# 4. Build your main app only if src/main.cpp exists yet
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
  add_executable(my_app "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
  target_link_libraries(my_app PRIVATE my_core_lib)
endif()

# 5. Tests
enable_testing()
add_subdirectory(tests)
