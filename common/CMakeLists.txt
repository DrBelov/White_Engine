# Common library components

# Memory management library
set(WL_MEMORY_SOURCES
    wl_memory/wayland_memory.cpp
)

# Add XDG protocol sources (generated in main CMakeLists.txt)
if(XDG_PROTOCOL_SOURCES)
    set(WL_MEMORY_SOURCES
        ${WL_MEMORY_SOURCES}
        ${XDG_PROTOCOL_SOURCES}
    )
endif()

# IPC library (when enabled)
if(ENABLE_IPC)
    set(IPC_SOURCES
        ipc/wayland_ipc.cpp
    )
    add_compile_definitions(ENABLE_IPC)
endif()

# Common library sources (truly common components only)
set(COMMON_SOURCES
    wayland_buffer.cpp
    ${WL_MEMORY_SOURCES}
)

if(ENABLE_IPC)
    set(COMMON_SOURCES
        ${COMMON_SOURCES}
        ${IPC_SOURCES}
    )
endif()

# Create common static library
add_library(white-common STATIC ${COMMON_SOURCES})
target_link_libraries(white-common ${WLCLIENT_LDFLAGS})

# Export the library for other subdirectories
set(WHITE_COMMON_LIBRARY white-common PARENT_SCOPE)