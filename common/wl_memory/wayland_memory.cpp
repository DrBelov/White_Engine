#include "wayland_memory.hpp"

namespace wl_memory {

// Version-aware deletion functions
namespace {

void delete_data_device(wl_data_device* data_device) {
    if (get_version_of_object(data_device) >= WL_DATA_DEVICE_RELEASE_SINCE_VERSION) {
        wl_data_device_release(data_device);
    } else {
        wl_data_device_destroy(data_device);
    }
}

void delete_output(wl_output* output) {
#if defined(WL_OUTPUT_RELEASE_SINCE_VERSION)
    if (get_version_of_object(output) >= WL_OUTPUT_RELEASE_SINCE_VERSION) {
        wl_output_release(output);
    } else {
        wl_output_destroy(output);
    }
#else
    wl_output_destroy(output);
#endif
}

void delete_keyboard(wl_keyboard* keyboard) {
    if (get_version_of_object(keyboard) >= WL_KEYBOARD_RELEASE_SINCE_VERSION)
        wl_keyboard_release(keyboard);
    else
        wl_keyboard_destroy(keyboard);
}

void delete_pointer(wl_pointer* pointer) {
    if (get_version_of_object(pointer) >= WL_POINTER_RELEASE_SINCE_VERSION)
        wl_pointer_release(pointer);
    else
        wl_pointer_destroy(pointer);
}

void delete_seat(wl_seat* seat) {
    if (get_version_of_object(seat) >= WL_SEAT_RELEASE_SINCE_VERSION)
        wl_seat_release(seat);
    else
        wl_seat_destroy(seat);
}

void delete_touch(wl_touch* touch) {
    if (get_version_of_object(touch) >= WL_TOUCH_RELEASE_SINCE_VERSION)
        wl_touch_release(touch);
    else
        wl_touch_destroy(touch);
}

} // namespace

// Core Wayland object traits implementations
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_display, wl_display_disconnect)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_registry)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_compositor)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_surface)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_shm)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_shm_pool)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_buffer)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_callback)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_seat, delete_seat)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_keyboard, delete_keyboard)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_pointer, delete_pointer)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_touch, delete_touch)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_shell)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_shell_surface)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(wl_region)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_data_device, delete_data_device)
IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(wl_output, delete_output)

// XDG shell object traits implementations (for x86 builds)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(xdg_wm_base)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(xdg_surface)
IMPLEMENT_WAYLAND_OBJECT_TRAITS(xdg_toplevel)

} // namespace wl_memory