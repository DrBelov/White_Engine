# Application component libraries

# Application-specific wayland components
set(APP_WAYLAND_SOURCES
    wayland_application.cpp
)

if(false)
else()
    # For x86, build XDG applications and create libraries
    # XDG protocol files are generated in main CMakeLists.txt

    # X86 default application sources (using centralized XDG protocol generation)
    set(X86_DEFAULT_SOURCES
        wayland_application.cpp
        x86/x86_default_application.cpp
    )

    # Add XDG protocol sources if available
    if(XDG_PROTOCOL_SOURCES)
        set(X86_DEFAULT_SOURCES
            ${X86_DEFAULT_SOURCES}
            ${XDG_PROTOCOL_SOURCES}
        )
    endif()

    # Create X86 application library
    add_library(x86-default-app STATIC ${X86_DEFAULT_SOURCES})
    target_link_libraries(x86-default-app white-common ${WLCLIENT_LDFLAGS} ${WHITE_RENDERER_LIBRARY})

    # Export libraries for main applications
    set(X86_DEFAULT_LIBRARY x86-default-app PARENT_SCOPE)
endif()