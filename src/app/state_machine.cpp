#include "app/state_machine.hpp"
namespace kindlelichess::app {
bool transition(AppState& state, MainState next) {
    switch (state.main) {
        case MainState::FirstRun: if (next == MainState::SignedOut) { state.main = next; return true; } break;
        case MainState::SignedOut: if (next == MainState::Authorizing || next == MainState::FirstRun) { state.main = next; return true; } break;
        case MainState::Authorizing: if (next == MainState::Lobby || next == MainState::SignedOut) { state.main = next; return true; } break;
        case MainState::Lobby: if (next == MainState::Challenging || next == MainState::InGame || next == MainState::SignedOut) { state.main = next; return true; } break;
        case MainState::Challenging: if (next == MainState::Lobby || next == MainState::InGame || next == MainState::SignedOut) { state.main = next; return true; } break;
        case MainState::InGame: if (next == MainState::GameFinished || next == MainState::Lobby || next == MainState::SignedOut) { state.main = next; return true; } break;
        case MainState::GameFinished: if (next == MainState::Lobby || next == MainState::SignedOut) { state.main = next; return true; } break;
    }
    return false;
}
void enter_unresolved_action(AppState& state) { state.overlay = OverlayState::ActionUnresolved; }
}
