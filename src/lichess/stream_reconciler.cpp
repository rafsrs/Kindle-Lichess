#include "lichess/stream_reconciler.hpp"
#include "lichess/uci_normalizer.hpp"

#include <sstream>

namespace kindlelichess::lichess {

std::vector<std::string> normalize_server_history(const std::string& moves_field) {
    std::vector<std::string> out;
    std::istringstream ss(moves_field);
    std::string mv;
    while (ss >> mv) out.push_back(normalize_server_uci(mv));
    return out;
}

ReconcileResult reconcile_game_state(const std::string& server_moves_field, const std::string& pending_domain_move) {
    ReconcileResult result;
    auto moves = normalize_server_history(server_moves_field);
    if (!result.game.replayUciHistory(moves)) {
        result.ok = false;
        result.error = "Invalid canonical server move history.";
        return result;
    }
    result.ok = true;
    if (!pending_domain_move.empty()) {
        for (const auto& mv : moves) {
            if (mv == pending_domain_move) { result.pending_confirmed = true; break; }
        }
    }
    return result;
}

} // namespace kindlelichess::lichess
