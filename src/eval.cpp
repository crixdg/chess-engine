#include "eval.h"

#include "board.h"
#include "types.h"

namespace {

constexpr int PIECE_VALUES[7] = {0, 100, 320, 330, 500, 900, 0};
constexpr int TEMPO = 10;

} // namespace

int evaluate(const Board &board) {
  int score = TEMPO;
  for (Piece p : board.squares) {
    if (p == EMPTY) {
      continue;
    }
    int value = PIECE_VALUES[type_of(p)];
    score += (color_of(p) == board.side_to_move) ? value : -value;
  }
  return score;
}
