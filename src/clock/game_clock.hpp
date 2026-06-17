#pragma once
namespace kindlelichess::clock {
struct ClockSnapshot { long white_ms = 0; long black_ms = 0; bool white_to_move = true; long server_mono_ms = 0; bool connected = true; };
ClockSnapshot interpolate(const ClockSnapshot& server, long now_mono_ms);
}
