file(GLOB_RECURSE AppSource CONFIGURE_DEPENDS
    *.cpp
    *.c
)

add_executable(ScantyFabricBrowser ${AppSource})
target_link_libraries(ScantyFabricBrowser PRIVATE ScantyFabric adkostatt::Socket)
