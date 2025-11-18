#ifndef WAYLAND_MEMORY_HPP
#define WAYLAND_MEMORY_HPP

#include <memory>
#include <wayland-client.h>

#include "xdg-shell-client-protocol.h"

namespace wl_memory {

// Forward declarations
template <typename T>
struct ObjectTraits;

// Version checking utility
template <typename T>
uint32_t get_version_of_object(T* obj) {
    return wl_proxy_get_version(reinterpret_cast<wl_proxy*>(obj));
}

// Custom deleter that uses ObjectTraits
struct Deleter {
    template <typename T>
    void operator()(T* obj) {
        if (obj) {
            ObjectTraits<T>::deleter(obj);
        }
    }
};

// RAII wrapper class for automatic memory management
template <typename T>
class Object : public std::unique_ptr<T, Deleter> {
public:
    Object() = default;
    explicit Object(T* obj) : std::unique_ptr<T, Deleter>(obj) {}

    uint32_t id() const {
        T* ptr = std::unique_ptr<T, Deleter>::get();
        if (!ptr) return 0;
        return wl_proxy_get_id(reinterpret_cast<wl_proxy*>(ptr));
    }
};

// Helper to create RAII objects
template <typename T>
Object<T> wrap(T* obj) {
    return Object<T>(obj);
}

// Bind helper
template <typename T>
Object<T> bind_registry(wl_registry* registry, uint32_t name, uint32_t version) {
    return wrap(static_cast<T*>(
        wl_registry_bind(registry, name, ObjectTraits<T>::interface, version)));
}

// Macro to declare and implement object traits
#define DECLARE_WAYLAND_OBJECT_TRAITS(TYPE) \
    template <> \
    struct ObjectTraits<TYPE> { \
        static const wl_interface* interface; \
        static void (*deleter)(TYPE*); \
    };

#define IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(TYPE, DELETER) \
    const wl_interface* ObjectTraits<TYPE>::interface = &TYPE##_interface; \
    void (*ObjectTraits<TYPE>::deleter)(TYPE*) = &DELETER;

#define IMPLEMENT_WAYLAND_OBJECT_TRAITS(TYPE) \
    IMPLEMENT_WAYLAND_OBJECT_TRAITS_WITH_DELETER(TYPE, TYPE##_destroy)

// Core Wayland object traits declarations
DECLARE_WAYLAND_OBJECT_TRAITS(wl_display)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_registry)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_compositor)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_surface)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_shm)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_shm_pool)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_buffer)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_callback)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_seat)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_keyboard)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_pointer)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_touch)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_shell)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_shell_surface)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_region)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_data_device)
DECLARE_WAYLAND_OBJECT_TRAITS(wl_output)

// XDG shell object traits (for x86 builds)
DECLARE_WAYLAND_OBJECT_TRAITS(xdg_surface)
DECLARE_WAYLAND_OBJECT_TRAITS(xdg_toplevel)
DECLARE_WAYLAND_OBJECT_TRAITS(xdg_wm_base)

// Type aliases for convenience
using Display = Object<wl_display>;
using Registry = Object<wl_registry>;
using Compositor = Object<wl_compositor>;
using Surface = Object<wl_surface>;
using Shm = Object<wl_shm>;
using ShmPool = Object<wl_shm_pool>;
using Buffer = Object<wl_buffer>;
using Callback = Object<wl_callback>;
using Seat = Object<wl_seat>;
using Keyboard = Object<wl_keyboard>;
using Pointer = Object<wl_pointer>;
using Touch = Object<wl_touch>;
using Shell = Object<wl_shell>;
using ShellSurface = Object<wl_shell_surface>;
using Region = Object<wl_region>;
using DataDevice = Object<wl_data_device>;
using Output = Object<wl_output>;

// XDG shell type aliases (for x86 builds)
using XdgWmBase = Object<xdg_wm_base>;
using XdgSurface = Object<xdg_surface>;
using XdgToplevel = Object<xdg_toplevel>;

} // namespace wl_memory

#endif // WAYLAND_MEMORY_HPP