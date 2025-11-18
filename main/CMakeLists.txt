# Main application executables

# wl_memory
if(BUILD_APPLICATIONS)
    # X86 default application
    add_executable(x86-default x86/main_default.cpp)
    target_link_libraries(
        x86-default
        x86-default-app
        ${WLCLIENT_LDFLAGS})
endif()