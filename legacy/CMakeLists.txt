# Legacy executables

# Exporter executable
add_executable(xdg_default xdg_default.cpp ${XDG_PROTOCOL_SOURCES})
target_link_libraries(xdg_default ${WLCLIENT_LDFLAGS})