#include "chess/chess_game.hpp"
#include "lichess/stream_reconciler.hpp"
#include <iostream>

int main() {
    kindlelichess::chess::ChessGame game;
    std::cout << "KindleLichess core " << game.fen() << "\n";
    return 0;
}
