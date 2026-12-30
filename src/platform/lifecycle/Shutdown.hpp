/**
 * @file Shutdown.hpp
 * @brief The process shutdown flag, flipped by the signal handlers before
 *        Core::shutdown(). /ready consults it so that Kubernetes stops sending
 *        traffic while in-flight requests complete.
 */

#pragma once

#include <atomic>

namespace Core {

inline std::atomic<bool> shutting_down_flag{false};

inline void begin_shutdown() {
    shutting_down_flag.store(true);
}
inline bool is_shutting_down() {
    return shutting_down_flag.load();
}

}  // namespace Core
