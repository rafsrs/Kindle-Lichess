#pragma once

namespace kindlelichess::chess {

struct Move {
    int from = -1;
    int to = -1;
    char promotion = 0; // q/r/b/n when the move promotes a pawn
    bool en_passant = false;
    bool castle = false;
};

} // namespace kindlelichess::chess
