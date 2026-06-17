#include "lichess/uci_normalizer.hpp"

namespace kindlelichess::lichess {

static std::string map_castle(const std::string& move, bool server_to_domain) {
    if (move.size() < 4) return move;
    std::string head = move.substr(0, 4);
    std::string rest = move.substr(4);
    if (server_to_domain) {
        if (head == "e1h1") return "e1g1" + rest;
        if (head == "e1a1") return "e1c1" + rest;
        if (head == "e8h8") return "e8g8" + rest;
        if (head == "e8a8") return "e8c8" + rest;
    } else {
        if (head == "e1g1") return "e1h1" + rest;
        if (head == "e1c1") return "e1a1" + rest;
        if (head == "e8g8") return "e8h8" + rest;
        if (head == "e8c8") return "e8a8" + rest;
    }
    return move;
}

std::string normalize_server_uci(const std::string& server_uci) { return map_castle(server_uci, true); }
std::string encode_domain_uci_for_server(const std::string& domain_uci) { return map_castle(domain_uci, false); }

bool is_standard_castle_pair(const std::string& a, const std::string& b) {
    if (a == b) return true;
    return normalize_server_uci(a) == normalize_server_uci(b) && encode_domain_uci_for_server(normalize_server_uci(a)) == a;
}

bool pending_move_matches(const std::string& pending_domain_uci, const std::string& canonical_server_uci) {
    return pending_domain_uci == normalize_server_uci(canonical_server_uci);
}

} // namespace kindlelichess::lichess
