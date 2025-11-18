#include "wayland_buffer.hpp"
#include "wl_memory/wayland_memory.hpp"
#include "wl_shm_helper.h"
#include <sys/mman.h>
#include <unistd.h>
#include <stdexcept>

using namespace common;

WaylandBuffer::WaylandBuffer(struct wl_shm* shm, int width, int height)
    : width_(width)
    , height_(height)
    , stride_(width * 4)
    , size_(stride_ * height) {

    create_shared_memory_file();
    map_memory();

    struct wl_shm_pool* pool = wl_shm_create_pool(shm, fd_, size_);
    if (!pool) {
        throw std::runtime_error("Failed to create shared memory pool");
    }

    buffer_ = wl_memory::wrap(wl_shm_pool_create_buffer(pool, 0, width_, height_,
                                       stride_, WL_SHM_FORMAT_ARGB8888));

    wl_shm_pool_destroy(pool);

    if (!buffer_) {
        throw std::runtime_error("Failed to create buffer");
    }
}

WaylandBuffer::~WaylandBuffer() {
    if (memory_) {
        munmap(memory_, size_);
    }
    if (fd_ >= 0) {
        close(fd_);
    }
}

WaylandBuffer::WaylandBuffer(WaylandBuffer&& other) noexcept
    : buffer_(std::move(other.buffer_))
    , memory_(other.memory_)
    , fd_(other.fd_)
    , width_(other.width_)
    , height_(other.height_)
    , stride_(other.stride_)
    , size_(other.size_) {
    other.memory_ = nullptr;
    other.fd_ = -1;
}

WaylandBuffer& WaylandBuffer::operator=(WaylandBuffer&& other) noexcept {
    if (this != &other) {
        this->~WaylandBuffer();

        buffer_ = std::move(other.buffer_);
        memory_ = other.memory_;
        fd_ = other.fd_;
        width_ = other.width_;
        height_ = other.height_;
        stride_ = other.stride_;
        size_ = other.size_;

        other.memory_ = nullptr;
        other.fd_ = -1;
    }
    return *this;
}

void WaylandBuffer::create_shared_memory_file() {
    fd_ = shm_helper::allocate_shm_file(size_);
    if (fd_ < 0) {
        throw std::runtime_error("Failed to create shared memory file");
    }
}

void WaylandBuffer::map_memory() {
    memory_ = static_cast<uint32_t*>(
        mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0));

    if (memory_ == MAP_FAILED) {
        memory_ = nullptr;
        throw std::runtime_error("Failed to map shared memory");
    }
}