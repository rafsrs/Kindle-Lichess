#pragma once

#include "chess/move.hpp"

#include <array>
#include <string>
#include <vector>

namespace kindlelichess::chess {

bool in_bounds(int r, int f);
int sq(int r, int f);
int row_of(int s);
int file_of(int s);
bool is_white_piece(char p);
bool is_black_piece(char p);
bool is_empty(char p);
char piece_type(char p);
std::string square_name(int s);
int parse_square(const std::string& s);

struct Position {
    std::array<char, 64> squares{};
    bool white_active = true;
    bool castle_white_short = true;
    bool castle_white_long = true;
    bool castle_black_short = true;
    bool castle_black_long = true;
    int ep_square = -1;
    int halfmove_clock = 0;
    int fullmove_number = 1;
    std::vector<std::string> move_log_uci;
};

class ChessGame {
public:
    ChessGame();

    void reset();
    const Position& state() const;
    const std::string& status() const;
    const std::vector<std::string>& uciMoves() const;
    bool whiteToMove() const;
    char pieceAt(int s) const;
    std::string fen() const;

    std::vector<Move> legalMoves() const;
    std::vector<Move> legalMovesFrom(int from) const;
    bool needsPromotionChoice(int from, int to) const;
    bool makeMove(int from, int to, char promotion = 0);
    bool makeUciMove(const std::string& uci);
    bool replayUciHistory(const std::vector<std::string>& moves);

    bool isInsufficientMaterial() const;
    bool isFiftyMoveDraw() const;
    bool isThreefoldRepetition() const;
    bool isCheckmate() const;
    bool isStalemate() const;
    std::string gameOverMessage() const;
    std::string resultString() const;

private:
    Position pos;
    std::string message;

    static int clampIntLocal(int v, int lo, int hi);
    std::string positionKey(const Position& p) const;
    int kingSquare(bool white) const;
    bool isSquareAttacked(int target, bool byWhite) const;
    bool enemyAt(int s, bool white) const;
    char capturedPieceForMove(const Move& m) const;
    void addMove(std::vector<Move>& out, int from, int to, char promo = 0, bool ep = false, bool castle = false) const;
    void addSlide(std::vector<Move>& out, int from, const int dirs[][2], int n, bool white) const;
    void generatePseudo(std::vector<Move>& out) const;
    void applyNoHistory(const Move& m);
    void updateStatus();
};

} // namespace kindlelichess::chess
