#pragma once

#include "board.h"
#include "move.h"

constexpr int MATE_SCORE = 100000;

struct SearchResult {
  Move best_move;
  int score = 0;
};

SearchResult search(const Board &board, int depth);
