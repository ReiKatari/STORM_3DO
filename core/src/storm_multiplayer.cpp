#include "storm_multiplayer.hpp"
#include <cstring>

namespace storm {

MultiplayerManager::MultiplayerManager() {
    std::memset(&status_, 0, sizeof(status_));
}

MultiplayerManager::~MultiplayerManager() = default;

int MultiplayerManager::start(void*, int, const char*, int mode, const char*, int port, int, const char* room_name) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::memset(&status_, 0, sizeof(status_));
    status_.mode = mode;
    status_.port = port;
    if (room_name) {
        std::strncpy(status_.room_name, room_name, sizeof(status_.room_name) - 1);
    }
    std::strncpy(status_.status_text, "3DO netplay uses unified relay transport", sizeof(status_.status_text) - 1);
    return 0;
}

void MultiplayerManager::stop(void*) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::memset(&status_, 0, sizeof(status_));
}

void MultiplayerManager::on_core_reloaded(void*, int, const char*) {}
void MultiplayerManager::attach_to_core(void*, int) {}
void MultiplayerManager::detach_from_core(void*) {}

void MultiplayerManager::get_status(Storm3doLinkStatus* out_status) const {
    if (!out_status) return;
    std::lock_guard<std::mutex> lock(mutex_);
    *out_status = status_;
}

int MultiplayerManager::poll_printer_image(uint32_t*, int, int* out_w, int* out_h) {
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    return 0;
}

int MultiplayerManager::discover_lan(Storm3doLanRoom*, int, int) {
    return 0;
}

} // namespace storm
