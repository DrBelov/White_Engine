#include "wayland_application.hpp"
#include "common/wl_memory/wayland_memory.hpp"
#include "renderer/renderer_interface.hpp"

#include <stdexcept>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>

#include <wayland-client-protocol.h>

using namespace base;

//Listeners
namespace {
    const struct wl_registry_listener registry_listener = {
        .global = WaylandApplication::registry_global,
        .global_remove = [](void*, struct wl_registry*, uint32_t) {},
    };

    const struct wl_callback_listener frame_listener = {
        .done = WaylandApplication::frame_done,
    };

    const struct wl_pointer_listener pointer_listener = {
        .enter = WaylandApplication::pointer_enter,
        .leave = WaylandApplication::pointer_leave,
        .motion = WaylandApplication::pointer_motion,
        .button = WaylandApplication::pointer_button,
        .axis = [](void *data, struct wl_pointer*, uint32_t, uint32_t, wl_fixed_t) {},
    };

    const struct wl_keyboard_listener keyboard_listener = {
        .keymap = [](void*, struct wl_keyboard*, uint32_t, int32_t, uint32_t) {},
        .enter = [](void*, struct wl_keyboard*, uint32_t, struct wl_surface*, struct wl_array*) {},
        .leave = [](void*, struct wl_keyboard*, uint32_t, struct wl_surface*) {},
        .key = [](void*, struct wl_keyboard*, uint32_t, uint32_t, uint32_t, uint32_t) {},
        .modifiers = [](void*, struct wl_keyboard*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {},
    };

    const struct wl_touch_listener touch_listener = {
        .down = [](void*, struct wl_touch*, uint32_t, uint32_t, struct wl_surface*,
                  int32_t, wl_fixed_t, wl_fixed_t) {},
        .up = [](void*, struct wl_touch*, uint32_t, uint32_t, int32_t) {},
        .motion = [](void*, struct wl_touch*, uint32_t, int32_t, wl_fixed_t, wl_fixed_t) {},
        .frame = [](void*, struct wl_touch*) {},
        .cancel = [](void*, struct wl_touch*) {},
    };

    const struct wl_seat_listener seat_listener = {
        .capabilities = [](void*, struct wl_seat*, uint32_t){},
        .name = [](void*, wl_seat*, const char*){},
    };
}

WaylandApplication::WaylandApplication(const std::string& app_id, renderer::RendererType renderer_type)
    : app_id_(app_id) {
    std::memset(&state_, 0, sizeof(common::WaylandClientState));
}

WaylandApplication::~WaylandApplication() {
    cleanup_renderer();
}

void WaylandApplication::registry_global(void* data, struct wl_registry* registry,
                                      uint32_t name, const char* interface, uint32_t version) {
    auto* app = static_cast<WaylandApplication*>(data);

    printf("%d %s %d\n", name, interface, version);

    if (strcmp(interface, wl_compositor_interface.name) == 0) {
        app->state_.wl_compositor = wl_memory::bind_registry<wl_compositor>(registry, name, 1);
    } else if (strcmp(interface, wl_shm_interface.name) == 0) {
        app->state_.wl_shm = wl_memory::bind_registry<wl_shm>(registry, name, 1);
    } else if(strcmp(interface, wl_shell_interface.name) == 0) {
        app->state_.wl_shell = wl_memory::bind_registry<wl_shell>(registry, name, 1);
    } else if(strcmp(interface, wl_seat_interface.name) == 0) {
        app->state_.wl_seat = wl_memory::bind_registry<wl_seat>(registry, name, 1);

        app->state_.wl_pointer = wl_memory::wrap(wl_seat_get_pointer(app->state_.wl_seat.get()));
        if(app->state_.wl_pointer) {
            wl_pointer_add_listener(app->state_.wl_pointer.get(), &pointer_listener, app);
            printf("\twl_pointer=%p\n", app->state_.wl_pointer.get());
        }

        app->state_.wl_keyboard = wl_memory::wrap(wl_seat_get_keyboard(app->state_.wl_seat.get()));
        if(app->state_.wl_keyboard) {
            wl_keyboard_add_listener(app->state_.wl_keyboard.get(), &keyboard_listener, app);
            printf("\twl_keyboard=%p\n", app->state_.wl_keyboard.get());
        }

        // app->state_.wl_touch = wl_memory::wrap(wl_seat_get_touch(app->state_.wl_seat.get()));
        // if(app->state_.wl_touch) {
        //     wl_touch_add_listener(app->state_.wl_touch.get(), &touch_listener, app);
        //     printf("\twl_touch=%p\n", app->state_.wl_touch.get());
        // }
    } else {
        app->bind_additional_globals(data, registry, name, interface, version);
    }
}

void WaylandApplication::pointer_enter(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                                       struct wl_surface *surface, wl_fixed_t surface_x,
                                       wl_fixed_t surface_y) {
    printf("%s %s pointer=%p surface=%p\n", __FILE__, __FUNCTION__, wl_pointer, surface);

    auto* app = static_cast<WaylandApplication*>(data);
    app->on_pointer_enter(surface_x, surface_y);
}

void WaylandApplication::pointer_leave(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                                       struct wl_surface *surface) {
    printf("%s %s pointer=%p surface=%p\n", __FILE__, __FUNCTION__, wl_pointer, surface);

    auto* app = static_cast<WaylandApplication*>(data);
    app->on_pointer_leave(0, 0);
}

void WaylandApplication::pointer_motion(void *data, struct wl_pointer *wl_pointer, uint32_t time,
                                        wl_fixed_t surface_x, wl_fixed_t surface_y) {
    printf("%s %s pointer=%p %f %f\n", __FILE__, __FUNCTION__, wl_pointer,
        wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));

    auto* app = static_cast<WaylandApplication*>(data);
    app->on_pointer_motion(surface_x, surface_y);
}

void WaylandApplication::pointer_button(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                                        uint32_t time, uint32_t button, uint32_t state) {
    printf("%s %s pointer=%p %d %d\n", __FILE__, __FUNCTION__, wl_pointer, button, state);

    auto* app = static_cast<WaylandApplication*>(data);
    app->on_pointer_button(button, state);
}

void WaylandApplication::init_wayland() {
    state_.wl_display = wl_memory::wrap(wl_display_connect(nullptr));
    if (!state_.wl_display) {
        throw std::runtime_error("Failed to connect to Wayland display");
    }

    state_.wl_registry = wl_memory::wrap(wl_display_get_registry(state_.wl_display.get()));
    wl_registry_add_listener(state_.wl_registry.get(), &registry_listener, this);

    wl_display_roundtrip(state_.wl_display.get());
}

void WaylandApplication::create_root_surface() {
    root_surface_ = wl_memory::wrap(wl_compositor_create_surface(state_.wl_compositor.get()));
    if (!root_surface_) {
        throw std::runtime_error("Failed to create surface");
    }

    wl_frame_callback_ = wl_memory::wrap(wl_surface_frame(root_surface_.get()));
    wl_callback_add_listener(wl_frame_callback_.get(), &frame_listener, this);
}

renderer::RendererType WaylandApplication::get_current_renderer_type() const {
    return renderer_ ? renderer_->get_type() : renderer::RendererType::NONE;
}

void WaylandApplication::frame_done(void* data, struct wl_callback* cb, uint32_t time) {
    printf("%s %s cb=%p time=%d\n", __FILE__, __FUNCTION__, cb, time);

    auto* app = static_cast<WaylandApplication*>(data);

    /* Destroy this callback */
    app->wl_frame_callback_.reset();

    /* Request another frame */
    app->wl_frame_callback_ = wl_memory::wrap(wl_surface_frame(app->root_surface_.get()));
    wl_callback_add_listener(app->wl_frame_callback_.get(), &frame_listener, app);

    /* Actual draw */
    if (app->renderer_) {
        app->render_frame(app->renderer_.get());

        wl_surface_damage(app->root_surface_.get(), 0, 0, WIDTH, HEIGHT);
        wl_surface_commit(app->root_surface_.get());
    }
}

void WaylandApplication::run() {
    init_wayland();
    create_root_surface();
    setup();

    while (wl_display_dispatch(state_.wl_display.get()) != -1) {
        // Allow derived classes to handle additional events (like IPC)
        handle_additional_events();
        printf(".");
    }
}

void WaylandApplication::cleanup_renderer() {
    renderer_.reset();
}