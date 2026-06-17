#include "test_support.hpp"
#include "chess/chess_game.hpp"
using namespace kindlelichess::chess;

TEST_CASE(UT_CHESS_START_POSITION) {
    ChessGame g;
    CHECK_EQ(g.legalMoves().size(), 20u);
    CHECK_TRUE(g.fen().find("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1") == 0);
}

TEST_CASE(UT_CHESS_REPLAY_AND_MATE) {
    ChessGame g;
    CHECK_TRUE(g.replayUciHistory({"f2f3", "e7e5", "g2g4", "d8h4"}));
    CHECK_TRUE(g.isCheckmate());
    CHECK_EQ(g.resultString(), std::string("0-1"));
}

TEST_CASE(UT_CHESS_CASTLE_PROMOTION_EN_PASSANT) {
    ChessGame castle;
    CHECK_TRUE(castle.replayUciHistory({"e2e4","e7e5","g1f3","b8c6","f1c4","g8f6","e1g1"}));
    CHECK_EQ(castle.pieceAt(parse_square("g1")), 'K');
    CHECK_EQ(castle.pieceAt(parse_square("f1")), 'R');

    ChessGame ep;
    CHECK_TRUE(ep.replayUciHistory({"e2e4","a7a6","e4e5","d7d5","e5d6"}));
    CHECK_EQ(ep.pieceAt(parse_square("d6")), 'P');
    CHECK_EQ(ep.pieceAt(parse_square("d5")), '.');

    ChessGame promo;
    CHECK_TRUE(promo.replayUciHistory({"a2a4","h7h5","a4a5","h5h4","a5a6","h4h3","a6b7","h3g2","b7a8q"}));
    CHECK_EQ(promo.pieceAt(parse_square("a8")), 'Q');
}

TEST_CASE(UT_CHESS_INVALID_REMOTE_INPUT_DOES_NOT_MUTATE) {
    ChessGame g;
    auto fen = g.fen();
    CHECK_TRUE(!g.replayUciHistory({"e2e5"}));
    CHECK_EQ(g.fen(), fen);
}
