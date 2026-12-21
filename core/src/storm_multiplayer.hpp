#ifndef STORM_MULTIPLAYER_HPP
#define STORM_MULTIPLAYER_HPP

#include "storm_3do_core.h"
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace storm {

class MultiplayerManager {
public:
    MultiplayerManager();
    ~MultiplayerManager();

    int start(void* core, int platform, const char* game_title,
              int mode, const char* host_ip, int port, int clock_port, const char* room_name);
    void stop(void* core);
    void on_core_reloaded(void* core, int platform, const char* game_title);
    void attach_to_core(void* core, int platform);
    void detach_from_core(void* core);
    void get_status(Storm3doLinkStatus* out_status) const;
    int poll_printer_image(uint32_t* dst_rgba, int max_pixels, int* out_w, int* out_h);
    static int discover_lan(Storm3doLanRoom* out_rooms, int max_rooms, int timeout_ms);

private:
    mutable std::mutex mutex_;
    Storm3doLinkStatus status_{};
};

} // namespace storm

#endif // STORM_MULTIPLAYER_HPP
