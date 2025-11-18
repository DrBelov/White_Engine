#ifndef WAYLAND_IPC_HPP
#define WAYLAND_IPC_HPP

#include <string>
#include <functional>
#include <sys/epoll.h>
#include <wayland-client.h>

namespace ipc {

class WaylandIPC {
public:
    static constexpr int BUF_SIZE = 256;
    static constexpr int MAX_EVENTS = 10;
    static constexpr const char* DEFAULT_SOCKET_PATH = "/tmp/flutter_wam_events.soc";

    using MessageHandler = std::function<void(int client_fd, const std::string& message)>;

private:
    std::string socket_path_;
    int server_fd_;
    int client_fd_;
    int epfd_;
    struct epoll_event events_[MAX_EVENTS];
    MessageHandler message_handler_;
    bool initialized_;

public:
    explicit WaylandIPC(const std::string& socket_path = DEFAULT_SOCKET_PATH);
    ~WaylandIPC();

    bool initialize();
    void cleanup();
    void set_message_handler(MessageHandler handler);
    void dispatch_events();
    bool send_to_client(const std::string& message);
    bool has_client() const { return client_fd_ != -1; }

private:
    int set_nonblocking(int fd);
    void handle_server_event();
    void handle_client_event();
    void handle_client_message(int fd, const std::string& message);
};

class ClientAreaDetector {
public:
    static constexpr int DEFAULT_EDGE = 50;
    static constexpr int DEFAULT_WIDTH = 1920;
    static constexpr int DEFAULT_HEIGHT = 1080;

private:
    int edge_;
    int width_;
    int height_;

public:
    ClientAreaDetector(int edge = DEFAULT_EDGE, int width = DEFAULT_WIDTH, int height = DEFAULT_HEIGHT);
    bool is_client_area(int x, int y) const;
    void set_dimensions(int width, int height, int edge);
};

class WaylandEventForwarder {
private:
    WaylandIPC* ipc_;
    ClientAreaDetector detector_;
    bool client_area_entered_;

public:
    explicit WaylandEventForwarder(WaylandIPC* ipc);

    void handle_pointer_enter(wl_fixed_t surface_x, wl_fixed_t surface_y);
    void handle_pointer_leave(wl_fixed_t surface_x, wl_fixed_t surface_y);
    void handle_pointer_motion(wl_fixed_t surface_x, wl_fixed_t surface_y);
    void handle_pointer_button(uint32_t button, uint32_t state);

    bool is_client_area_entered() const { return client_area_entered_; }
    void set_client_area_dimensions(int width, int height, int edge);
};

} // namespace ipc

#endif // WAYLAND_IPC_HPP