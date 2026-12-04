#include "board.h"
#include "types.h"

#include <gtest/gtest.h>

TEST(BoardEval, StartPositionIsEqual) {
  Board board;
  ASSERT_TRUE(board.load_fen(START_FEN));
  EXPECT_EQ(board.evaluate(), 0);
}

TEST(BoardEval, ScoresMaterialForSideToMove) {
  Board board;

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/8/3QK3 w - - 0 1"));
  EXPECT_EQ(board.evaluate(), 900);

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/8/3QK3 b - - 0 1"));
  EXPECT_EQ(board.evaluate(), -900);

  // white R+B+P = 930, black N+N+P+P = 840
  ASSERT_TRUE(board.load_fen("4k3/pp6/2n2n2/8/8/8/P7/R1B1K3 w - - 0 1"));
  EXPECT_EQ(board.evaluate(), 90);

  ASSERT_TRUE(board.load_fen("4k3/pp6/2n2n2/8/8/8/P7/R1B1K3 b - - 0 1"));
  EXPECT_EQ(board.evaluate(), -90);
}
