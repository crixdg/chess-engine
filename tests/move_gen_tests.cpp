#include "board.h"
#include "move.h"
#include "types.h"

#include <algorithm>
#include <gtest/gtest.h>
#include <vector>

TEST(BoardMoveGen, KingCannotMoveIntoCheck) {
  Board board;
  std::vector<Move> moves;

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/3r4/4K3 w - - 0 1"));
  board.generate_legal_moves(moves);
  EXPECT_EQ(moves.size(), 2u);
  EXPECT_TRUE(std::ranges::contains(moves, Move(4, 11))); // e1d2
  EXPECT_TRUE(std::ranges::contains(moves, Move(4, 5)));  // e1f1
}

TEST(BoardMakeMove, UpdatesState) {
  Board board;

  ASSERT_TRUE(board.load_fen(START_FEN));
  EXPECT_EQ(board.make_move(Move(12, 28)).to_fen(), // e2e4, no ep without adjacent pawn
            "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");

  ASSERT_TRUE(board.load_fen("4k3/8/8/8/3p4/8/4P3/4K3 w - - 0 1"));
  EXPECT_EQ(board.make_move(Move(12, 28)).to_fen(), // e2e4, ep set
            "4k3/8/8/8/3pP3/8/8/4K3 b - e3 0 1");

  ASSERT_TRUE(board.load_fen("rnbqkbnr/ppp1p1pp/8/3pPp2/8/8/PPPP1PPP/RNBQKBNR w KQkq f6 0 3"));
  EXPECT_EQ(board.make_move(Move(36, 45)).to_fen(), // e5f6 en passant
            "rnbqkbnr/ppp1p1pp/5P2/3p4/8/8/PPPP1PPP/RNBQKBNR b KQkq - 0 3");

  ASSERT_TRUE(board.load_fen("8/4P3/8/8/8/8/8/k6K w - - 0 1"));
  EXPECT_EQ(board.make_move(Move(52, 60, PieceType::QUEEN)).to_fen(), // e7e8q
            "4Q3/8/8/8/8/8/8/k6K b - - 0 1");

  ASSERT_TRUE(board.load_fen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"));
  EXPECT_EQ(board.make_move(Move(4, 6)).to_fen(), // e1g1 castling
            "r3k2r/8/8/8/8/8/8/R4RK1 b kq - 1 1");

  ASSERT_TRUE(board.load_fen("r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1"));
  EXPECT_EQ(board.make_move(Move(56, 0)).to_fen(), // a8xa1 drops Q and q
            "4k2r/8/8/8/8/8/8/r3K2R w Kk - 0 2");
}

TEST(BoardPerft, StartPosition) {
  Board board;
  ASSERT_TRUE(board.load_fen(START_FEN));
  EXPECT_EQ(board.perft(1), 20u);
  EXPECT_EQ(board.perft(2), 400u);
  EXPECT_EQ(board.perft(3), 8902u);
  EXPECT_EQ(board.perft(4), 197281u);
}

TEST(BoardPerft, Kiwipete) {
  Board board;
  ASSERT_TRUE(
      board.load_fen("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"));
  EXPECT_EQ(board.perft(1), 48u);
  EXPECT_EQ(board.perft(2), 2039u);
  EXPECT_EQ(board.perft(3), 97862u);
}

TEST(BoardPerft, EnPassantPins) {
  Board board;
  ASSERT_TRUE(board.load_fen("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"));
  EXPECT_EQ(board.perft(1), 14u);
  EXPECT_EQ(board.perft(2), 191u);
  EXPECT_EQ(board.perft(3), 2812u);
  EXPECT_EQ(board.perft(4), 43238u);
}

TEST(BoardPerft, Promotions) {
  Board board;
  ASSERT_TRUE(board.load_fen("r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"));
  EXPECT_EQ(board.perft(1), 6u);
  EXPECT_EQ(board.perft(2), 264u);
  EXPECT_EQ(board.perft(3), 9467u);
}

TEST(MoveUci, FormatsMoves) {
  EXPECT_EQ(to_uci(Move(12, 28)), "e2e4");
  EXPECT_EQ(to_uci(Move(52, 60, PieceType::QUEEN)), "e7e8q");
  EXPECT_EQ(to_uci(Move(9, 1, PieceType::KNIGHT)), "b2b1n");
}
