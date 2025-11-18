#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <cstring>
#include <cstdio>

#include "wayland_ipc.hpp"

using namespace ipc;

WaylandIPC::WaylandIPC(const std::string& socket_path)
    : socket_path_(socket_path), server_fd_(-1), client_fd_(-1), epfd_(-1), initialized_(false) {
}

WaylandIPC::~WaylandIPC() {
    cleanup();
}

bool WaylandIPC::initialize() {
    if (initialized_) {
        return true;
    }

    server_fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd_ == -1) {
        return false;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, socket_path_.c_str(), sizeof(addr.sun_path) - 1);
    unlink(socket_path_.c_str());

    if (bind(server_fd_, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

    if (chmod(socket_path_.c_str(), 0777) != 0) {
        close(server_fd_);
        server_fd_ = -1;
        unlink(socket_path_.c_str());
        return false;
    }

    if (listen(server_fd_, 5) == -1) {
        close(server_fd_);
        server_fd_ = -1;
        unlink(socket_path_.c_str());
        return false;
    }

    if (set_nonblocking(server_fd_) == -1) {
        close(server_fd_);
        server_fd_ = -1;
        unlink(socket_path_.c_str());
        return false;
    }

    epfd_ = epoll_create1(0);
    if (epfd_ == -1) {
        close(server_fd_);
        server_fd_ = -1;
        unlink(socket_path_.c_str());
        return false;
    }

    struct epoll_event ev = {.events = EPOLLIN, .data = {.fd = server_fd_}};
    if (epoll_ctl(epfd_, EPOLL_CTL_ADD, server_fd_, &ev) == -1) {
        close(epfd_);
        close(server_fd_);
        epfd_ = -1;
        server_fd_ = -1;
        unlink(socket_path_.c_str());
        return false;
    }

    initialized_ = true;
    printf("IPC Server listening on %s...\n", socket_path_.c_str());
    return true;
}

void WaylandIPC::cleanup() {
    if (client_fd_ != -1) {
        close(client_fd_);
        client_fd_ = -1;
    }
    if (epfd_ != -1) {
        close(epfd_);
        epfd_ = -1;
    }
    if (server_fd_ != -1) {
        close(server_fd_);
        server_fd_ = -1;
    }
    if (initialized_) {
        unlink(socket_path_.c_str());
        initialized_ = false;
    }
}

void WaylandIPC::set_message_handler(MessageHandler handler) {
    message_handler_ = handler;
}

int WaylandIPC::set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void WaylandIPC::dispatch_events() {
    if (!initialized_) return;

    int nfds = epoll_wait(epfd_, events_, MAX_EVENTS, 0);
    for (int i = 0; i < nfds; ++i) {
        int fd = events_[i].data.fd;

        if (fd == server_fd_ && client_fd_ == -1) {
            handle_server_event();
        } else if (fd == client_fd_) {
            handle_client_event();
        }
    }
}

void WaylandIPC::handle_server_event() {
    client_fd_ = accept(server_fd_, NULL, NULL);
    if (client_fd_ >= 0) {
        set_nonblocking(client_fd_);
        struct epoll_event cev = {.events = EPOLLIN | EPOLLET, .data = {.fd = client_fd_}};
        epoll_ctl(epfd_, EPOLL_CTL_ADD, client_fd_, &cev);
        printf("Client connected: fd=%d\n", client_fd_);
    }
}

void WaylandIPC::handle_client_event() {
    char buf[BUF_SIZE];
    ssize_t count = read(client_fd_, buf, sizeof(buf) - 1);
    if (count > 0) {
        buf[count] = '\0';
        handle_client_message(client_fd_, std::string(buf));
        printf("Received from fd %d: %s\n", client_fd_, buf);
    } else {
        if (count == 0 || (count == -1 && errno != EAGAIN)) {
            printf("Client disconnected: fd=%d\n", client_fd_);
            close(client_fd_);
            client_fd_ = -1;
            epoll_ctl(epfd_, EPOLL_CTL_DEL, client_fd_, NULL);
        }
    }
}

void WaylandIPC::handle_client_message(int fd, const std::string& message) {
    printf("Hook: handling message from fd %d: %s\n", fd, message.c_str());

    if (message_handler_) {
        message_handler_(fd, message);
    }

    char response[BUF_SIZE];
    snprintf(response, sizeof(response), "Server received: %s", message.c_str());
    write(fd, response, strlen(response));
}

bool WaylandIPC::send_to_client(const std::string& message) {
    if (client_fd_ == -1 || message.empty()) {
        return false;
    }

    ssize_t result = write(client_fd_, message.c_str(), message.length());
    return result > 0;
}

ClientAreaDetector::ClientAreaDetector(int edge, int width, int height)
    : edge_(edge), width_(width), height_(height) {
}

bool ClientAreaDetector::is_client_area(int x, int y) const {
    if (((x > edge_ && x < width_/2 - edge_) && (y > edge_ && y < height_/2 - edge_)) ||
        ((x > width_/2 + edge_ && x < width_ - edge_) && (y > edge_ && y < height_/2 - edge_)) ||
        ((x > edge_ && x < width_/2 - edge_) && (y > height_/2 + edge_ && y < height_ - edge_)) ||
        ((x > width_/2 + edge_ && x < width_ - edge_) && (y > height_/2 + edge_ && y < height_ - edge_))) {
        return true;
    }
    return false;
}

void ClientAreaDetector::set_dimensions(int width, int height, int edge) {
    width_ = width;
    height_ = height;
    edge_ = edge;
}

WaylandEventForwarder::WaylandEventForwarder(WaylandIPC* ipc)
    : ipc_(ipc), client_area_entered_(false) {
}

void WaylandEventForwarder::handle_pointer_enter(wl_fixed_t surface_x, wl_fixed_t surface_y) {
    if (!ipc_ || !ipc_->has_client()) return;

    if (detector_.is_client_area(wl_fixed_to_int(surface_x), wl_fixed_to_int(surface_y))) {
        char message[WaylandIPC::BUF_SIZE];
        snprintf(message, sizeof(message), "wl_pointer_enter %f %f\n",
                wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));
        ipc_->send_to_client(std::string(message));
    }
}

void WaylandEventForwarder::handle_pointer_leave(wl_fixed_t surface_x, wl_fixed_t surface_y) {
    if (!ipc_ || !ipc_->has_client()) return;

    char message[WaylandIPC::BUF_SIZE];
    snprintf(message, sizeof(message), "wl_pointer_leave %f %f\n",
            wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));
    ipc_->send_to_client(std::string(message));
}

void WaylandEventForwarder::handle_pointer_motion(wl_fixed_t surface_x, wl_fixed_t surface_y) {
    if (!ipc_ || !ipc_->has_client()) return;

    bool in_client_area = detector_.is_client_area(wl_fixed_to_int(surface_x), wl_fixed_to_int(surface_y));
    char message[WaylandIPC::BUF_SIZE];

    if (!in_client_area) {
        if (client_area_entered_) {
            client_area_entered_ = false;
            snprintf(message, sizeof(message), "wl_pointer_leave %f %f\n",
                    wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));
            ipc_->send_to_client(std::string(message));
        }
    } else {
        if (!client_area_entered_) {
            client_area_entered_ = true;
            snprintf(message, sizeof(message), "wl_pointer_enter %f %f\n",
                    wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));
            ipc_->send_to_client(std::string(message));
        } else {
            snprintf(message, sizeof(message), "wl_pointer_motion %f %f\n",
                    wl_fixed_to_double(surface_x), wl_fixed_to_double(surface_y));
            ipc_->send_to_client(std::string(message));
        }
    }
}

void WaylandEventForwarder::handle_pointer_button(uint32_t button, uint32_t state) {
    if (!ipc_ || !ipc_->has_client() || !client_area_entered_) return;

    char message[WaylandIPC::BUF_SIZE];
    snprintf(message, sizeof(message), "wl_pointer_button %d %d\n", button, state);
    ipc_->send_to_client(std::string(message));
}

void WaylandEventForwarder::set_client_area_dimensions(int width, int height, int edge) {
    detector_.set_dimensions(width, height, edge);
}