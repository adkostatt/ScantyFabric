find_package(doctest REQUIRED)
file(GLOB_RECURSE TestsSource CONFIGURE_DEPENDS
    *.cpp
    *.c
)

add_executable(ScantyFabricTests ${TestsSource})
target_link_libraries(ScantyFabricTests PRIVATE ScantyFabric doctest::doctest)

include(CTest)
include(doctest)
doctest_discover_tests(ScantyFabricTests)
