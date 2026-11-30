include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.18.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Grab all .cpp and .h files in tests/ (and any subfolders) automatically
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# Create the test executable from all discovered test files
add_executable(unit_tests ${TEST_SOURCES})

# Link against your core library and GoogleTest's main()
target_link_libraries(unit_tests PRIVATE
  my_core_lib
  GTest::gtest_main
)

# Automatically register all TEST() and TEST_F() cases with CTest
include(GoogleTest)
gtest_discover_tests(unit_tests)
