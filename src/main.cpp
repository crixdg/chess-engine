#include "board.h"
#include "eval.h"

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
    } else if (cmd == "quit") {
      break;
    } else if (!cmd.empty()) {
      std::cout << "invalid command\n";
    }
  }
}
