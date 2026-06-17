#include "chess/chess_game.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <map>
#include <sstream>
#include <utility>

namespace kindlelichess::chess {
namespace {

constexpr char kEmpty = '.';
constexpr std::array<char, 64> kInitialBoard = {
    'r','n','b','q','k','b','n','r',
    'p','p','p','p','p','p','p','p',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    '.','.','.','.','.','.','.','.',
    'P','P','P','P','P','P','P','P',
    'R','N','B','Q','K','B','N','R',
};

using Step = std::pair<int, int>;
constexpr std::array<Step, 8> kKnightSteps{{{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}}};
constexpr std::array<Step, 8> kKingSteps{{{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}}};
constexpr std::array<Step, 4> kDiagonalSteps{{{-1,-1},{-1,1},{1,-1},{1,1}}};
constexpr std::array<Step, 4> kStraightSteps{{{-1,0},{1,0},{0,-1},{0,1}}};
constexpr std::array<char, 4> kPromotionChoices{{'q','r','b','n'}};

bool same_side(char piece, bool white) {
    return piece != kEmpty && is_white_piece(piece) == white;
}

bool other_side(char piece, bool white) {
    return piece != kEmpty && is_white_piece(piece) != white;
}

std::string side_name(bool white) {
    return white ? "White" : "Black";
}

void push_candidate(std::vector<Move>& moves, int from, int to, char promotion = 0, bool en_passant = false, bool castle = false) {
    moves.push_back(Move{from, to, promotion, en_passant, castle});
}

} // namespace

bool in_bounds(int r, int f) { return r >= 0 && r <= 7 && f >= 0 && f <= 7; }
int sq(int r, int f) { return (r * 8) + f; }
int row_of(int s) { return s / 8; }
int file_of(int s) { return s % 8; }
bool is_white_piece(char p) { return p >= 'A' && p <= 'Z'; }
bool is_black_piece(char p) { return p >= 'a' && p <= 'z'; }
bool is_empty(char p) { return p == kEmpty; }
char piece_type(char p) { return static_cast<char>(std::tolower(static_cast<unsigned char>(p))); }

std::string square_name(int s) {
    if (s < 0 || s >= 64) return "??";
    return {static_cast<char>('a' + file_of(s)), static_cast<char>('8' - row_of(s))};
}

int parse_square(const std::string& s) {
    if (s.length() != 2) return -1;
    const int file = s[0] - 'a';
    const int row = '8' - s[1];
    return in_bounds(row, file) ? sq(row, file) : -1;
}

ChessGame::ChessGame() { reset(); }

void ChessGame::reset() {
    pos = Position{};
    pos.squares = kInitialBoard;
    message.assign("White to move from the initial position.");
}

const Position& ChessGame::state() const { return pos; }
const std::string& ChessGame::status() const { return message; }
const std::vector<std::string>& ChessGame::uciMoves() const { return pos.move_log_uci; }
bool ChessGame::whiteToMove() const { return pos.white_active; }
char ChessGame::pieceAt(int s) const { return (s >= 0 && s < 64) ? pos.squares[s] : kEmpty; }

std::string ChessGame::fen() const {
    std::ostringstream fen;
    for (int rank = 0; rank < 8; ++rank) {
        int blanks = 0;
        for (int file = 0; file < 8; ++file) {
            const char piece = pos.squares[sq(rank, file)];
            if (piece == kEmpty) {
                ++blanks;
                continue;
            }
            if (blanks > 0) {
                fen << blanks;
                blanks = 0;
            }
            fen << piece;
        }
        if (blanks > 0) fen << blanks;
        if (rank != 7) fen << '/';
    }

    std::string rights;
    if (pos.castle_white_short) rights.push_back('K');
    if (pos.castle_white_long) rights.push_back('Q');
    if (pos.castle_black_short) rights.push_back('k');
    if (pos.castle_black_long) rights.push_back('q');

    fen << (pos.white_active ? " w " : " b ");
    fen << (rights.empty() ? "-" : rights) << ' ';
    fen << (pos.ep_square == -1 ? "-" : square_name(pos.ep_square));
    fen << ' ' << pos.halfmove_clock << ' ' << pos.fullmove_number;
    return fen.str();
}

std::vector<Move> ChessGame::legalMoves() const {
    std::vector<Move> candidates;
    generatePseudo(candidates);

    std::vector<Move> accepted;
    accepted.reserve(candidates.size());
    const bool mover_is_white = pos.white_active;
    for (const Move& candidate : candidates) {
        ChessGame trial(*this);
        trial.applyNoHistory(candidate);
        const int king = trial.kingSquare(mover_is_white);
        if (king != -1 && !trial.isSquareAttacked(king, !mover_is_white)) {
            accepted.push_back(candidate);
        }
    }
    return accepted;
}

std::vector<Move> ChessGame::legalMovesFrom(int from) const {
    std::vector<Move> filtered;
    for (const Move& move : legalMoves()) {
        if (move.from == from) filtered.push_back(move);
    }
    return filtered;
}

bool ChessGame::needsPromotionChoice(int from, int to) const {
    return std::any_of(legalMoves().begin(), legalMoves().end(), [=](const Move& move) {
        return move.from == from && move.to == to && move.promotion != 0;
    });
}

bool ChessGame::makeMove(int from, int to, char promotion) {
    if (from < 0 || to < 0 || from >= 64 || to >= 64) {
        message.assign("Illegal move.");
        return false;
    }

    const char desired_promotion = static_cast<char>(std::tolower(static_cast<unsigned char>(promotion)));
    for (const Move& move : legalMoves()) {
        if (move.from != from || move.to != to) continue;
        if (move.promotion != 0 && move.promotion != (desired_promotion == 0 ? 'q' : desired_promotion)) continue;

        std::string uci = square_name(move.from) + square_name(move.to);
        if (move.promotion != 0) uci.push_back(move.promotion);
        applyNoHistory(move);
        pos.move_log_uci.emplace_back(std::move(uci));
        updateStatus();
        return true;
    }

    message.assign("Illegal move.");
    return false;
}

bool ChessGame::makeUciMove(const std::string& uci) {
    if (uci.length() != 4 && uci.length() != 5) return false;
    const int from = parse_square(uci.substr(0, 2));
    const int to = parse_square(uci.substr(2, 2));
    return makeMove(from, to, uci.length() == 5 ? uci[4] : 0);
}

bool ChessGame::replayUciHistory(const std::vector<std::string>& moves) {
    ChessGame replay;
    for (const std::string& uci : moves) {
        if (!replay.makeUciMove(uci)) return false;
    }
    *this = replay;
    return true;
}

bool ChessGame::isInsufficientMaterial() const {
    std::vector<int> remaining;
    remaining.reserve(8);
    for (int square = 0; square < 64; ++square) {
        const char type = piece_type(pos.squares[square]);
        if (type != 0 && type != kEmpty && type != 'k') remaining.push_back(square);
    }

    if (remaining.empty()) return true;
    if (remaining.size() == 1) {
        const char lone = piece_type(pos.squares[remaining.front()]);
        return lone == 'b' || lone == 'n';
    }

    bool bishops_only = true;
    int bishop_color = -1;
    for (int square : remaining) {
        if (piece_type(pos.squares[square]) != 'b') {
            bishops_only = false;
            break;
        }
        const int color = (row_of(square) + file_of(square)) % 2;
        if (bishop_color == -1) bishop_color = color;
        if (bishop_color != color) return false;
    }
    return bishops_only;
}

bool ChessGame::isFiftyMoveDraw() const { return pos.halfmove_clock >= 100; }

bool ChessGame::isThreefoldRepetition() const {
    std::map<std::string, int> occurrences;
    ChessGame replay;
    ++occurrences[replay.positionKey(replay.pos)];

    for (const std::string& uci : pos.move_log_uci) {
        if (!replay.makeUciMove(uci)) return false;
        const std::string key = replay.positionKey(replay.pos);
        if (++occurrences[key] >= 3) return true;
    }
    return false;
}

bool ChessGame::isCheckmate() const {
    if (!legalMoves().empty()) return false;
    const int king = kingSquare(pos.white_active);
    return king != -1 && isSquareAttacked(king, !pos.white_active);
}

bool ChessGame::isStalemate() const {
    if (!legalMoves().empty()) return false;
    const int king = kingSquare(pos.white_active);
    return king != -1 && !isSquareAttacked(king, !pos.white_active);
}

std::string ChessGame::gameOverMessage() const {
    if (isCheckmate()) return side_name(!pos.white_active) + " wins by checkmate.";
    const std::array<std::pair<bool, const char*>, 4> draw_reasons{{
        {isStalemate(), "Draw by stalemate."},
        {isInsufficientMaterial(), "Draw by insufficient material."},
        {isFiftyMoveDraw(), "Draw by fifty-move rule."},
        {isThreefoldRepetition(), "Draw by threefold repetition."},
    }};
    for (const auto& reason : draw_reasons) {
        if (reason.first) return reason.second;
    }
    return "";
}

std::string ChessGame::resultString() const {
    if (isCheckmate()) {
        return pos.white_active ? "0-1" : "1-0";
    }
    const bool drawn = isStalemate() || isInsufficientMaterial() || isFiftyMoveDraw() || isThreefoldRepetition();
    if (drawn) return "1/2-1/2";
    return "*";
}

int ChessGame::clampIntLocal(int v, int lo, int hi) { return std::max(lo, std::min(hi, v)); }

std::string ChessGame::positionKey(const Position& p) const {
    std::string key(p.squares.begin(), p.squares.end());
    key.push_back(p.white_active ? 'W' : 'B');
    key.push_back(p.castle_white_short ? 'K' : '.');
    key.push_back(p.castle_white_long ? 'Q' : '.');
    key.push_back(p.castle_black_short ? 'k' : '.');
    key.push_back(p.castle_black_long ? 'q' : '.');
    key += p.ep_square == -1 ? "__" : square_name(p.ep_square);
    return key;
}

char ChessGame::capturedPieceForMove(const Move& m) const {
    if (!m.en_passant) return pieceAt(m.to);
    const int victim = is_white_piece(pieceAt(m.from)) ? m.to + 8 : m.to - 8;
    return pieceAt(victim);
}

bool ChessGame::enemyAt(int s, bool white) const { return other_side(pieceAt(s), white); }

int ChessGame::kingSquare(bool white) const {
    const char wanted = white ? 'K' : 'k';
    const auto found = std::find(pos.squares.begin(), pos.squares.end(), wanted);
    return found == pos.squares.end() ? -1 : static_cast<int>(found - pos.squares.begin());
}

bool ChessGame::isSquareAttacked(int target, bool byWhite) const {
    if (target < 0 || target >= 64) return false;
    const int rank = row_of(target);
    const int file = file_of(target);

    const int pawn_rank = rank + (byWhite ? 1 : -1);
    if (in_bounds(pawn_rank, file - 1) && pos.squares[sq(pawn_rank, file - 1)] == (byWhite ? 'P' : 'p')) return true;
    if (in_bounds(pawn_rank, file + 1) && pos.squares[sq(pawn_rank, file + 1)] == (byWhite ? 'P' : 'p')) return true;

    auto leaper_attacks = [&](const auto& steps, char attacking_piece) {
        for (const Step& step : steps) {
            const int rr = rank + step.first;
            const int ff = file + step.second;
            if (in_bounds(rr, ff) && pos.squares[sq(rr, ff)] == attacking_piece) return true;
        }
        return false;
    };
    if (leaper_attacks(kKnightSteps, byWhite ? 'N' : 'n')) return true;
    if (leaper_attacks(kKingSteps, byWhite ? 'K' : 'k')) return true;

    auto ray_attacks = [&](const auto& directions, char first, char second) {
        for (const Step& direction : directions) {
            int rr = rank + direction.first;
            int ff = file + direction.second;
            while (in_bounds(rr, ff)) {
                const char seen = pos.squares[sq(rr, ff)];
                if (seen == kEmpty) {
                    rr += direction.first;
                    ff += direction.second;
                    continue;
                }
                if (is_white_piece(seen) == byWhite && (piece_type(seen) == first || piece_type(seen) == second)) {
                    return true;
                }
                break;
            }
        }
        return false;
    };
    return ray_attacks(kDiagonalSteps, 'b', 'q') || ray_attacks(kStraightSteps, 'r', 'q');
}

void ChessGame::addMove(std::vector<Move>& out, int from, int to, char promo, bool ep, bool castle) const {
    push_candidate(out, from, to, promo, ep, castle);
}

void ChessGame::addSlide(std::vector<Move>& out, int from, const int dirs[][2], int n, bool white) const {
    for (int index = 0; index < n; ++index) {
        const Step direction{dirs[index][0], dirs[index][1]};
        int rank = row_of(from) + direction.first;
        int file = file_of(from) + direction.second;
        while (in_bounds(rank, file)) {
            const int target = sq(rank, file);
            const char occupant = pos.squares[target];
            if (occupant == kEmpty) {
                push_candidate(out, from, target);
            } else {
                if (other_side(occupant, white)) push_candidate(out, from, target);
                break;
            }
            rank += direction.first;
            file += direction.second;
        }
    }
}

void ChessGame::generatePseudo(std::vector<Move>& out) const {
    const bool white = pos.white_active;

    auto emit_promotions = [&](int from, int to, bool ep = false) {
        for (char piece : kPromotionChoices) push_candidate(out, from, to, piece, ep);
    };

    auto emit_step_piece = [&](int from, const auto& steps) {
        const int rank = row_of(from);
        const int file = file_of(from);
        for (const Step& step : steps) {
            const int rr = rank + step.first;
            const int ff = file + step.second;
            if (in_bounds(rr, ff)) {
                const int target = sq(rr, ff);
                if (!same_side(pos.squares[target], white)) {
                    push_candidate(out, from, target);
                }
            }
        }
    };

    auto emit_castling = [&](int from) {
        if (white) {
            const int e1 = sq(7, 4);
            if (from != e1 || isSquareAttacked(e1, false)) return;
            if (pos.castle_white_short && pos.squares[sq(7, 5)] == kEmpty && pos.squares[sq(7, 6)] == kEmpty &&
                !isSquareAttacked(sq(7, 5), false) && !isSquareAttacked(sq(7, 6), false)) {
                push_candidate(out, from, sq(7, 6), 0, false, true);
            }
            if (pos.castle_white_long && pos.squares[sq(7, 3)] == kEmpty && pos.squares[sq(7, 2)] == kEmpty && pos.squares[sq(7, 1)] == kEmpty &&
                !isSquareAttacked(sq(7, 3), false) && !isSquareAttacked(sq(7, 2), false)) {
                push_candidate(out, from, sq(7, 2), 0, false, true);
            }
        } else {
            const int e8 = sq(0, 4);
            if (from != e8 || isSquareAttacked(e8, true)) return;
            if (pos.castle_black_short && pos.squares[sq(0, 5)] == kEmpty && pos.squares[sq(0, 6)] == kEmpty &&
                !isSquareAttacked(sq(0, 5), true) && !isSquareAttacked(sq(0, 6), true)) {
                push_candidate(out, from, sq(0, 6), 0, false, true);
            }
            if (pos.castle_black_long && pos.squares[sq(0, 3)] == kEmpty && pos.squares[sq(0, 2)] == kEmpty && pos.squares[sq(0, 1)] == kEmpty &&
                !isSquareAttacked(sq(0, 3), true) && !isSquareAttacked(sq(0, 2), true)) {
                push_candidate(out, from, sq(0, 2), 0, false, true);
            }
        }
    };

    for (int from = 0; from < 64; ++from) {
        const char piece = pos.squares[from];
        if (!same_side(piece, white)) continue;

        const int rank = row_of(from);
        const int file = file_of(from);
        switch (piece_type(piece)) {
        case 'p': {
            const int forward = white ? -1 : 1;
            const int home_rank = white ? 6 : 1;
            const int final_rank = white ? 0 : 7;
            const int next_rank = rank + forward;
            if (in_bounds(next_rank, file) && pos.squares[sq(next_rank, file)] == kEmpty) {
                const int one_step = sq(next_rank, file);
                if (next_rank == final_rank) {
                    emit_promotions(from, one_step);
                } else {
                    push_candidate(out, from, one_step);
                    const int jump_rank = rank + (forward * 2);
                    if (rank == home_rank && in_bounds(jump_rank, file) && pos.squares[sq(jump_rank, file)] == kEmpty) {
                        push_candidate(out, from, sq(jump_rank, file));
                    }
                }
            }
            for (int side_step : {-1, 1}) {
                const int capture_file = file + side_step;
                if (!in_bounds(next_rank, capture_file)) continue;
                const int target = sq(next_rank, capture_file);
                const bool ep = target == pos.ep_square && pos.squares[target] == kEmpty;
                if (!ep && !other_side(pos.squares[target], white)) continue;
                if (next_rank == final_rank) emit_promotions(from, target, ep);
                else push_candidate(out, from, target, 0, ep);
            }
            break;
        }
        case 'n':
            emit_step_piece(from, kKnightSteps);
            break;
        case 'b': {
            constexpr int dirs[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
            addSlide(out, from, dirs, 4, white);
            break;
        }
        case 'r': {
            constexpr int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
            addSlide(out, from, dirs, 4, white);
            break;
        }
        case 'q': {
            constexpr int dirs[8][2] = {{-1,-1},{-1,1},{1,-1},{1,1},{-1,0},{1,0},{0,-1},{0,1}};
            addSlide(out, from, dirs, 8, white);
            break;
        }
        case 'k':
            emit_step_piece(from, kKingSteps);
            emit_castling(from);
            break;
        default:
            break;
        }
    }
}

void ChessGame::applyNoHistory(const Move& m) {
    const char moving = pieceAt(m.from);
    const bool mover_white = is_white_piece(moving);
    const char captured = capturedPieceForMove(m);

    pos.ep_square = -1;
    pos.halfmove_clock = (piece_type(moving) == 'p' || captured != kEmpty) ? 0 : pos.halfmove_clock + 1;

    if (moving == 'K') {
        pos.castle_white_short = false;
        pos.castle_white_long = false;
    }
    if (moving == 'k') {
        pos.castle_black_short = false;
        pos.castle_black_long = false;
    }

    auto revoke_rook_right = [&](int square) {
        if (square == sq(7, 0)) pos.castle_white_long = false;
        if (square == sq(7, 7)) pos.castle_white_short = false;
        if (square == sq(0, 0)) pos.castle_black_long = false;
        if (square == sq(0, 7)) pos.castle_black_short = false;
    };
    revoke_rook_right(m.from);
    revoke_rook_right(m.to);

    pos.squares[m.from] = kEmpty;
    pos.squares[m.to] = moving;

    if (m.en_passant) {
        const int captured_square = mover_white ? m.to + 8 : m.to - 8;
        if (captured_square >= 0 && captured_square < 64) pos.squares[captured_square] = kEmpty;
    }

    if (m.castle) {
        if (m.to == sq(7, 6)) { pos.squares[sq(7, 5)] = 'R'; pos.squares[sq(7, 7)] = kEmpty; }
        if (m.to == sq(7, 2)) { pos.squares[sq(7, 3)] = 'R'; pos.squares[sq(7, 0)] = kEmpty; }
        if (m.to == sq(0, 6)) { pos.squares[sq(0, 5)] = 'r'; pos.squares[sq(0, 7)] = kEmpty; }
        if (m.to == sq(0, 2)) { pos.squares[sq(0, 3)] = 'r'; pos.squares[sq(0, 0)] = kEmpty; }
    }

    if (m.promotion != 0) {
        pos.squares[m.to] = mover_white ? static_cast<char>(std::toupper(static_cast<unsigned char>(m.promotion))) : m.promotion;
    }

    if (piece_type(moving) == 'p' && std::abs(row_of(m.from) - row_of(m.to)) == 2) {
        pos.ep_square = sq((row_of(m.from) + row_of(m.to)) / 2, file_of(m.from));
    }

    if (!pos.white_active) ++pos.fullmove_number;
    pos.white_active = (pos.white_active == false);
}

void ChessGame::updateStatus() {
    const bool side = pos.white_active;
    const int king = kingSquare(side);
    const bool checked = king != -1 && isSquareAttacked(king, !side);
    if (legalMoves().empty()) {
        message = checked ? side_name(side) + " is checkmated." : "Stalemate.";
    } else {
        message = side_name(side) + (checked ? " to move. Check." : " to move.");
    }
}

} // namespace kindlelichess::chess
