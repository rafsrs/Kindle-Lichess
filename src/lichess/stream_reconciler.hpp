#pragma once
#include "chess/chess_game.hpp"
#include <string>
#include <vector>

namespace kindlelichess::lichess {

struct ReconcileResult {
    bool ok = false;
    bool pending_confirmed = false;
    std::string error;
    chess::ChessGame game;
};

std::vector<std::string> normalize_server_history(const std::string& moves_field);
ReconcileResult reconcile_game_state(const std::string& server_moves_field, const std::string& pending_domain_move = "");

} // namespace kindlelichess::lichess
