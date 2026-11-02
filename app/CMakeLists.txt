file(GLOB_RECURSE AppSource CONFIGURE_DEPENDS
    *.cpp
    *.c
)

add_executable(ScantyFabric ${AppSource})
target_link_libraries(ScantyFabric PRIVATE ScantyFabric)
