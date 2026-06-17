#pragma once
#include <string>

namespace kindlelichess::lichess {

bool is_standard_castle_pair(const std::string& a, const std::string& b);
std::string normalize_server_uci(const std::string& server_uci);
std::string encode_domain_uci_for_server(const std::string& domain_uci);
bool pending_move_matches(const std::string& pending_domain_uci, const std::string& canonical_server_uci);

} // namespace kindlelichess::lichess
