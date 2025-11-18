#ifndef WAYLAND_BUFFER_HPP
#define WAYLAND_BUFFER_HPP

#include <wayland-client.h>
#include <cstdint>

#include "wl_memory/wayland_memory.hpp"

namespace common {

class WaylandBuffer {
public:
    WaylandBuffer(struct wl_shm* shm, int width, int height);
    ~WaylandBuffer();

    // Delete copy operations
    WaylandBuffer(const WaylandBuffer&) = delete;
    WaylandBuffer& operator=(const WaylandBuffer&) = delete;

    // Allow move operations
    WaylandBuffer(WaylandBuffer&&) noexcept;
    WaylandBuffer& operator=(WaylandBuffer&&) noexcept;

    struct wl_buffer* get_buffer() const { return buffer_.get(); }
    uint32_t* get_memory() const { return memory_; }
    int get_size() const { return size_; }

private:
    void create_shared_memory_file();
    void map_memory();

    wl_memory::Buffer buffer_;
    uint32_t* memory_ = nullptr;
    int fd_ = -1;
    int width_ = 0;
    int height_ = 0;
    int stride_ = 0;
    int size_ = 0;
};

} // namespace common

#endif // WAYLAND_BUFFER_HPP