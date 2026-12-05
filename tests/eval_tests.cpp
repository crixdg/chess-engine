#include "board.h"
#include "eval.h"
#include "types.h"

#include <gtest/gtest.h>

TEST(Eval, StartPositionScoresTempo) {
  Board board;
  ASSERT_TRUE(board.load_fen(START_FEN));
  EXPECT_EQ(evaluate(board), 10);

  ASSERT_TRUE(board.load_fen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1"));
  EXPECT_EQ(evaluate(board), 10);
}

TEST(Eval, ScoresMaterialForSideToMove) {
  Board board;

  // side to move also gets the 10 tempo bonus
  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));
  EXPECT_EQ(evaluate(board), 910);

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/8/3QK3 b - - 0 1"));
  EXPECT_EQ(evaluate(board), -890);

  // white R+B+P = 930, black N+N+P+P = 840
  ASSERT_TRUE(board.load_fen("4k3/pp6/2n2n2/8/8/8/P7/R1B1K3 w - - 0 1"));
  EXPECT_EQ(evaluate(board), 100);

  ASSERT_TRUE(board.load_fen("4k3/pp6/2n2n2/8/8/8/P7/R1B1K3 b - - 0 1"));
  EXPECT_EQ(evaluate(board), -80);
}
