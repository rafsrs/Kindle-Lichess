#include "test_support.hpp"
#include "lichess/uci_normalizer.hpp"
#include "lichess/stream_reconciler.hpp"
#include "lichess/endpoint_policy.hpp"
using namespace kindlelichess::lichess;

TEST_CASE(UT_UCI_CASTLING_NORMALIZATION) {
    CHECK_EQ(normalize_server_uci("e1h1"), std::string("e1g1"));
    CHECK_EQ(normalize_server_uci("e1a1"), std::string("e1c1"));
    CHECK_EQ(normalize_server_uci("e8h8"), std::string("e8g8"));
    CHECK_EQ(normalize_server_uci("e8a8"), std::string("e8c8"));
    CHECK_EQ(encode_domain_uci_for_server("e1g1"), std::string("e1h1"));
    CHECK_TRUE(pending_move_matches("e1g1", "e1h1"));
    CHECK_TRUE(!pending_move_matches("e1g1", "e1a1"));
}

TEST_CASE(UT_SYNC_RECONCILES_CANONICAL_HISTORY) {
    auto r = reconcile_game_state("e2e4 e7e5 g1f3 b8c6 f1c4 g8f6 e1h1", "e1g1");
    CHECK_TRUE(r.ok);
    CHECK_TRUE(r.pending_confirmed);
    CHECK_EQ(r.game.pieceAt(kindlelichess::chess::parse_square("g1")), 'K');
}

TEST_CASE(UT_CHALLENGE_POLICY) {
    CHECK_TRUE(evaluate_incoming_challenge("standard", "rapid", true).can_accept);
    CHECK_TRUE(!evaluate_incoming_challenge("chess960", "rapid", true).can_accept);
    CHECK_TRUE(!evaluate_incoming_challenge("standard", "blitz", true).can_accept);
    CHECK_TRUE(is_ga_challenge_preset("600", "0"));
    CHECK_TRUE(is_ga_challenge_preset("900", "10"));
    CHECK_TRUE(!is_ga_challenge_preset("300", "0"));
}
