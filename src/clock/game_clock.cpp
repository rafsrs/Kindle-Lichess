#include "clock/game_clock.hpp"
#include <algorithm>
namespace kindlelichess::clock {
ClockSnapshot interpolate(const ClockSnapshot& server, long now_mono_ms) {
    ClockSnapshot out = server;
    if (!server.connected) return out;
    long elapsed = std::max(0L, now_mono_ms - server.server_mono_ms);
    if (out.white_to_move) out.white_ms = std::max(0L, out.white_ms - elapsed);
    else out.black_ms = std::max(0L, out.black_ms - elapsed);
    return out;
}
}
