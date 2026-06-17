#pragma once
#include <string>
namespace kindlelichess::app {
enum class MainState { FirstRun, SignedOut, Authorizing, Lobby, Challenging, InGame, GameFinished };
enum class OverlayState { None, Offline, Reconnecting, RateLimited, FatalConfiguration, ActionUnresolved };
struct AppState { MainState main = MainState::FirstRun; OverlayState overlay = OverlayState::None; std::string active_game_id; };
bool transition(AppState& state, MainState next);
void enter_unresolved_action(AppState& state);
}
