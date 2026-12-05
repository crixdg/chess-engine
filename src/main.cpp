#include "board.h"
#include "eval.h"
#include "move.h"
#include "search.h"
#include "types.h"

#include <format>
#include <iostream>
#include <sstream>
#include <string>

int main() {
  Board board;
  board.load_fen(START_FEN);

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    std::string cmd;
    in >> cmd;

    if (cmd == "print") {
      board.print();
    } else if (cmd == "fen") {
      std::string fen;
      std::getline(in >> std::ws, fen);
      if (!board.load_fen(fen)) {
        std::cout << "invalid fen\n";
      }
    } else if (cmd == "to_fen") {
      std::cout << board.to_fen() << '\n';
    } else if (cmd == "eval") {
      int score = evaluate(board);
      if (board.side_to_move == BLACK) {
        score = -score;
      }
      std::cout << std::format("{:+.2f} (white side)\n", score / 100.0);
    } else if (cmd == "go") {
      int depth = 4;
      std::string option;
      if (in >> option && (option != "depth" || !(in >> depth) || depth < 1)) {
        std::cout << "invalid command\n";
      } else {
        SearchResult result = search(board, depth);
        int score = result.score;
        if (board.side_to_move == BLACK) {
          score = -score;
        }
        std::cout << std::format("score {:+.2f} (white side) bestmove {}\n", score / 100.0,
                                 result.best_move == Move() ? "0000" : to_uci(result.best_move));
      }
    } else if (cmd == "quit") {
      break;
    } else if (!cmd.empty()) {
      std::cout << "invalid command\n";
    }
  }
}
