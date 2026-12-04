#include "board.h"
#include "types.h"

#include <gtest/gtest.h>

TEST(BoardAttack, DoesNotWrapAroundEdges) {
  Board board;

  ASSERT_TRUE(board.load_fen("4k3/p7/8/8/8/8/7P/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(22, WHITE));  // g3 by pawn h2
  EXPECT_FALSE(board.is_square_attacked(24, WHITE)); // a4
  EXPECT_TRUE(board.is_square_attacked(41, BLACK));  // b6 by pawn a7
  EXPECT_FALSE(board.is_square_attacked(39, BLACK)); // h5

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/7N/8/8/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(46, WHITE));  // g6 by knight h4
  EXPECT_FALSE(board.is_square_attacked(41, WHITE)); // b6
  EXPECT_FALSE(board.is_square_attacked(16, WHITE)); // a3

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/7R/8/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(22, WHITE));  // g3 by rook h3
  EXPECT_FALSE(board.is_square_attacked(24, WHITE)); // a4

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/1B6/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(63, WHITE));  // h8 by bishop b2
  EXPECT_FALSE(board.is_square_attacked(17, WHITE)); // b3

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/3Q4/8/8/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(59, WHITE));  // d8 by queen d4
  EXPECT_TRUE(board.is_square_attacked(0, WHITE));   // a1 by queen d4
  EXPECT_FALSE(board.is_square_attacked(49, WHITE)); // b7

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/R1p5/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(10, WHITE));  // c2 by rook a2
  EXPECT_FALSE(board.is_square_attacked(15, WHITE)); // h2 blocked by c2

  ASSERT_TRUE(board.load_fen("7k/8/8/8/8/8/8/K7 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(9, WHITE));   // b2 by king a1
  EXPECT_FALSE(board.is_square_attacked(18, WHITE)); // c3, two from king a1
  EXPECT_FALSE(board.is_square_attacked(7, WHITE));  // h1
  EXPECT_TRUE(board.is_square_attacked(54, BLACK));  // g7 by king h8
  EXPECT_FALSE(board.is_square_attacked(56, BLACK)); // a8
}

TEST(BoardAttack, SlidersRespectColorAndBlockers) {
  Board board;

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/3q4/8/8/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(0, BLACK));  // a1 by queen d4
  EXPECT_FALSE(board.is_square_attacked(0, WHITE)); // a1, queen is black

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/R1N5/4K3 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(9, WHITE));   // b2 by rook a2
  EXPECT_FALSE(board.is_square_attacked(15, WHITE)); // h2 blocked by own knight c2
}
