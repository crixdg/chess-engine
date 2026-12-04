#include "board.h"
#include "move.h"
#include "search.h"

#include <gtest/gtest.h>

TEST(Search, CapturesHangingPiece) {
  Board board;
  ASSERT_TRUE(board.load_fen("4k3/8/8/3r4/8/8/3Q4/4K3 w - - 0 1"));
  EXPECT_EQ(search(board, 2).best_move, Move(11, 35)); // d2d5
}

TEST(Search, CapturesHangingPieceAsBlack) {
  Board board;
  ASSERT_TRUE(board.load_fen("4k3/3q4/8/8/3R4/8/8/4K3 b - - 0 1"));
  EXPECT_EQ(search(board, 2).best_move, Move(51, 27)); // d7d4
}

TEST(Search, DepthZeroScoresRootMovesStatically) {
  Board board;
  ASSERT_TRUE(board.load_fen("4k3/8/8/3r4/8/8/3Q4/4K3 w - - 0 1"));
  EXPECT_EQ(search(board, 0).best_move, Move(11, 35)); // d2d5
}

TEST(Search, FindsMateInOne) {
  Board board;
  ASSERT_TRUE(board.load_fen("6k1/5ppp/8/8/8/8/8/R5K1 w - - 0 1"));
  SearchResult result = search(board, 2);
  EXPECT_EQ(result.best_move, Move(0, 56)); // a1a8
  EXPECT_EQ(result.score, MATE_SCORE - 1);
}

TEST(Search, ScoresCheckmateAndStalemate) {
  Board board;

  ASSERT_TRUE(board.load_fen("R5k1/5ppp/8/8/8/8/8/6K1 b - - 0 1"));
  SearchResult result = search(board, 2);
  EXPECT_EQ(result.best_move, Move());
  EXPECT_EQ(result.score, -MATE_SCORE);

  ASSERT_TRUE(board.load_fen("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"));
  result = search(board, 2);
  EXPECT_EQ(result.best_move, Move());
  EXPECT_EQ(result.score, 0);
}
