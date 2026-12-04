#include "search.h"

#include "board.h"
#include "eval.h"
#include "move.h"
#include "types.h"

#include <algorithm>
#include <vector>

namespace {

int negamax(const Board &board, int depth, int ply) {
  if (depth <= 0) {
    return evaluate(board);
  }

  std::vector<Move> moves;
  board.generate_legal_moves(moves);
  if (moves.empty()) {
    bool in_check = board.is_square_attacked(board.king_squares[board.side_to_move],
                                             opposite_of(board.side_to_move));
    return in_check ? -MATE_SCORE + ply : 0;
  }

  int best = -MATE_SCORE - 1;
  for (Move m : moves) {
    best = std::max(best, -negamax(board.make_move(m), depth - 1, ply + 1));
  }
  return best;
}

} // namespace

SearchResult search(const Board &board, int depth) {
  std::vector<Move> moves;
  board.generate_legal_moves(moves);
  if (moves.empty()) {
    return {Move(), negamax(board, depth, 0)};
  }

  SearchResult result{Move(), -MATE_SCORE - 1};
  for (Move m : moves) {
    int score = -negamax(board.make_move(m), depth - 1, 1);
    if (score > result.score) {
      result = {m, score};
    }
  }
  return result;
}
