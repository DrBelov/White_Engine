#ifndef WAYLAND_CLIENT_STATE_H
#define WAYLAND_CLIENT_STATE_H

#include "common/wl_memory/wayland_memory.hpp"

namespace common {

struct WaylandClientState {
  // Global objects - automatically managed
  wl_memory::Display wl_display;
  wl_memory::Registry wl_registry;
  wl_memory::Compositor wl_compositor;
  wl_memory::Shm wl_shm;
  wl_memory::Seat wl_seat;
  wl_memory::Shell wl_shell;

  // Objects - automatically managed
  wl_memory::Keyboard wl_keyboard;
  wl_memory::Pointer wl_pointer;
  wl_memory::Touch wl_touch;
};

}

#endif // WAYLAND_CLIENT_STATE_H