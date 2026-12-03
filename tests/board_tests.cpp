#include "board.h"

#include <gtest/gtest.h>
#include <string>
#include <utility>

TEST(BoardFen, RoundTripsValidFens) {
  const std::string fens[] = {
      START_FEN,
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1",                                // bare kings
      "4k3/8/8/8/8/8/8/4K3 b - - 12 40",                              // black to move and counters
      "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",                    // sparse middlegame
      "4k3/7p/6n1/5b2/r2q4/8/P7/RN2KB1Q w - - 0 1",                   // all 12 letters, digits 1-8
      "4k3/4p3/8/8/4R3/8/8/4K3 w - - 0 1",                            // slider blocked
      "4k3/8/8/8/8/8/8/r3K3 w - - 0 1",                               // side to move in check
      "4k3/8/8/8/8/8/8/4K3 w - - 2147483647 2147483647",              // int max counters
      "rnbqkbnr/ppp1pppp/8/8/3pP3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 3", // ep, black to move
      "rnbqkbnr/ppp1pppp/8/3pP3/8/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 3", // ep, white to move
      "4k3/4P3/8/8/8/8/8/4K3 w - - 0 1", // white pawn in front of king, no check
      "4k3/8/8/8/8/8/4p3/4K3 b - - 0 1", // black pawn in front of king, no check
      "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", // kiwipete
  };
  for (const std::string &fen : fens) {
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), fen);
  }
}

TEST(BoardFen, RoundTripsEveryCastlingSubset) {
  const std::string rights[] = {"-",  "K",  "Q",  "k",   "q",   "KQ",  "Kk",  "Kq",
                                "Qk", "Qq", "kq", "KQk", "KQq", "Kkq", "Qkq", "KQkq"};
  for (const std::string &r : rights) {
    const std::string fen = "r3k2r/8/8/8/8/8/8/R3K2R w " + r + " - 0 1";
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), fen);
  }
}

TEST(BoardFen, RoundTripsBothEnPassantRanks) {
  const std::string fens[] = {
      "4k3/8/8/8/Pp6/8/8/4K3 b - a3 0 1", // rank 3, file a
      "4k3/8/8/8/6pP/8/8/4K3 b - h3 0 1", // rank 3, file h
      "4k3/8/8/pP6/8/8/8/4K3 w - a6 0 1", // rank 6, file a
      "4k3/8/8/6Pp/8/8/8/4K3 w - h6 0 1", // rank 6, file h
  };
  for (const std::string &fen : fens) {
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), fen);
  }
}

TEST(BoardFen, LoadsOptionalCounters) {
  const std::string cases[][2] = {
      // no counters
      {"4k3/8/8/8/8/8/8/4K3 w - -", "4k3/8/8/8/8/8/8/4K3 w - - 0 1"},
      // no fullmove
      {"4k3/8/8/8/8/8/8/4K3 w - - 7", "4k3/8/8/8/8/8/8/4K3 w - - 7 1"},
      // fullmove 0 becomes 1
      {"4k3/8/8/8/8/8/8/4K3 b - - 0 0", "4k3/8/8/8/8/8/8/4K3 b - - 0 1"},
      // fullmove 0 keeps the halfmove clock
      {"4k3/8/8/8/8/8/8/4K3 w - - 3 0", "4k3/8/8/8/8/8/8/4K3 w - - 3 1"},
      // no counters, non-default castling
      {"r3k2r/8/8/8/8/8/8/R3K2R b Kq -", "r3k2r/8/8/8/8/8/8/R3K2R b Kq - 0 1"},
      // no counters, en passant set
      {"4k3/8/8/3Pp3/8/8/8/4K3 w - e6", "4k3/8/8/3Pp3/8/8/8/4K3 w - e6 0 1"},
  };
  for (const auto &c : cases) {
    Board board;
    ASSERT_TRUE(board.load_fen(c[0])) << c[0];
    EXPECT_EQ(board.to_fen(), c[1]) << c[0];
  }
}

TEST(BoardFen, LoadsLeadingZerosInCounters) {
  const std::string cases[][2] = {
      // leading zeros
      {"4k3/8/8/8/8/8/8/4K3 w - - 05 007", "4k3/8/8/8/8/8/8/4K3 w - - 5 7"},
      // zero written as 00
      {"4k3/8/8/8/8/8/8/4K3 w - - 00 01", "4k3/8/8/8/8/8/8/4K3 w - - 0 1"},
      // decimal, not octal
      {"4k3/8/8/8/8/8/8/4K3 w - - 010 010", "4k3/8/8/8/8/8/8/4K3 w - - 10 10"},
      // digits that are not octal
      {"4k3/8/8/8/8/8/8/4K3 w - - 08 09", "4k3/8/8/8/8/8/8/4K3 w - - 8 9"},
      // more digits than int max, small value
      {"4k3/8/8/8/8/8/8/4K3 w - - 00000000005 1", "4k3/8/8/8/8/8/8/4K3 w - - 5 1"},
      // plus sign
      {"4k3/8/8/8/8/8/8/4K3 w - - +3 +7", "4k3/8/8/8/8/8/8/4K3 w - - 3 7"},
      // minus zero
      {"4k3/8/8/8/8/8/8/4K3 w - - -0 5", "4k3/8/8/8/8/8/8/4K3 w - - 0 5"},
  };
  for (const auto &c : cases) {
    Board board;
    ASSERT_TRUE(board.load_fen(c[0])) << c[0];
    EXPECT_EQ(board.to_fen(), c[1]) << c[0];
  }
}

TEST(BoardFen, LoadsExtraWhitespace) {
  const std::string want = "4k3/8/8/8/8/8/8/4K3 w - - 0 1";
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4K3  w - - 0 1",           // two spaces between fields
      "4k3/8/8/8/8/8/8/4K3    w   -  -   0    1", // more spaces
      "4k3/8/8/8/8/8/8/4K3\tw\t-\t-\t0\t1",       // tabs between fields
      " \t4k3/8/8/8/8/8/8/4K3 w - - 0 1",         // leading whitespace
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1 \t",         // trailing whitespace
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1\r",          // trailing carriage return
      "4k3/8/8/8/8/8/8/4K3 w - - ",               // trailing space after 4 fields
      "4k3/8/8/8/8/8/8/4K3 w - - 0 ",             // trailing space after 5 fields
  };
  for (const std::string &fen : fens) {
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), want) << fen;
  }
}

TEST(BoardFen, LoadsConsecutiveDigits) {
  const std::string want = "4k3/8/8/8/8/8/8/4K3 w - - 0 1";
  const std::string fens[] = {
      "4k3/44/8/8/8/8/8/4K3 w - - 0 1",       // two digits make an empty rank
      "4k3/11111111/8/8/8/8/8/4K3 w - - 0 1", // multiple splits
      "31k3/8/8/8/8/8/8/4K3 w - - 0 1",       // split before a piece
      "4k21/8/8/8/8/8/8/4K3 w - - 0 1",       // split after a piece
      "1111k111/8/8/8/8/8/8/4K3 w - - 0 1",   // split on both sides
  };
  for (const std::string &fen : fens) {
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), want) << fen;
  }
}

TEST(BoardFen, LoadsCastlingInAnyOrder) {
  const std::string cases[][2] = {
      {"qkQK", "KQkq"},     // reversed order
      {"kqKQ", "KQkq"},     // black first
      {"kQ", "Qk"},         // two letters out of order
      {"qK", "Kq"},         // two letters out of order
      {"KKkk", "Kk"},       // repeats, in order
      {"qqq", "q"},         // one letter three times
      {"KKQQkkqq", "KQkq"}, // every letter twice, in order
  };
  for (const auto &c : cases) {
    const std::string fen = "r3k2r/8/8/8/8/8/8/R3K2R w " + c[0] + " - 0 1";
    const std::string want = "r3k2r/8/8/8/8/8/8/R3K2R w " + c[1] + " - 0 1";
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.to_fen(), want) << fen;
  }
}

TEST(BoardFen, LoadsStartPosition) {
  Board board;

  ASSERT_TRUE(board.load_fen(START_FEN));
  const PieceType back_rank[8] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
  for (int file = 0; file < 8; ++file) {
    EXPECT_EQ(board.squares[file], make_piece(WHITE, back_rank[file])) << "file " << file;
    EXPECT_EQ(board.squares[8 + file], make_piece(WHITE, PAWN)) << "file " << file;
    EXPECT_EQ(board.squares[48 + file], make_piece(BLACK, PAWN)) << "file " << file;
    EXPECT_EQ(board.squares[56 + file], make_piece(BLACK, back_rank[file])) << "file " << file;
  }
  for (int sq = 16; sq < 48; ++sq) {
    EXPECT_EQ(board.squares[sq], EMPTY) << "square " << sq;
  }
  EXPECT_EQ(board.side_to_move, Color::WHITE);
  EXPECT_EQ(board.castling_rights, CASTLE_WK | CASTLE_WQ | CASTLE_BK | CASTLE_BQ);
  EXPECT_EQ(board.ep_square, NO_SQ);
  EXPECT_EQ(board.halfmove_clock, 0);
  EXPECT_EQ(board.fullmove_counter, 1);
}

TEST(BoardFen, LoadsEveryPieceLetter) {
  Board board;

  ASSERT_TRUE(board.load_fen("4k3/7p/6n1/5b2/r2q4/8/P7/RN2KB1Q w - - 0 1"));
  EXPECT_EQ(board.squares[60], make_piece(BLACK, KING));   // e8
  EXPECT_EQ(board.squares[55], make_piece(BLACK, PAWN));   // h7
  EXPECT_EQ(board.squares[46], make_piece(BLACK, KNIGHT)); // g6
  EXPECT_EQ(board.squares[37], make_piece(BLACK, BISHOP)); // f5
  EXPECT_EQ(board.squares[24], make_piece(BLACK, ROOK));   // a4
  EXPECT_EQ(board.squares[27], make_piece(BLACK, QUEEN));  // d4
  EXPECT_EQ(board.squares[8], make_piece(WHITE, PAWN));    // a2
  EXPECT_EQ(board.squares[0], make_piece(WHITE, ROOK));    // a1
  EXPECT_EQ(board.squares[1], make_piece(WHITE, KNIGHT));  // b1
  EXPECT_EQ(board.squares[4], make_piece(WHITE, KING));    // e1
  EXPECT_EQ(board.squares[5], make_piece(WHITE, BISHOP));  // f1
  EXPECT_EQ(board.squares[7], make_piece(WHITE, QUEEN));   // h1
  int pieces = 0;
  for (Piece p : board.squares) {
    pieces += (p != EMPTY);
  }
  EXPECT_EQ(pieces, 12);
}

TEST(BoardFen, LoadsEachCastlingRight) {
  const std::pair<std::string, int> cases[] = {
      {"-", 0}, {"K", CASTLE_WK}, {"Q", CASTLE_WQ}, {"k", CASTLE_BK}, {"q", CASTLE_BQ},
  };
  for (const auto &[rights, bits] : cases) {
    const std::string fen = "r3k2r/8/8/8/8/8/8/R3K2R w " + rights + " - 0 1";
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.castling_rights, bits) << fen;
  }
}

TEST(BoardFen, LoadsEnPassantSquareIndex) {
  const std::pair<std::string, int> cases[] = {
      {"4k3/8/8/8/Pp6/8/8/4K3 b - a3 0 1", 16}, // a3
      {"4k3/8/8/8/6pP/8/8/4K3 b - h3 0 1", 23}, // h3
      {"4k3/8/8/pP6/8/8/8/4K3 w - a6 0 1", 40}, // a6
      {"4k3/8/8/6Pp/8/8/8/4K3 w - h6 0 1", 47}, // h6
  };
  for (const auto &[fen, sq] : cases) {
    Board board;
    ASSERT_TRUE(board.load_fen(fen)) << fen;
    EXPECT_EQ(board.ep_square, sq) << fen;
  }
}

TEST(BoardFen, DropsImpossibleEnPassant) {
  const std::string cases[][2] = {
      // no pawn in front of the en passant square
      {"4k3/8/8/3P4/8/8/8/4K3 w - e6 0 1", "4k3/8/8/3P4/8/8/8/4K3 w - - 0 1"},
      // piece on the en passant square
      {"4k3/8/4n3/3Pp3/8/8/8/4K3 w - e6 0 1", "4k3/8/4n3/3Pp3/8/8/8/4K3 w - - 0 1"},
      // piece on the square the pawn came from
      {"4k3/4n3/8/3Pp3/8/8/8/4K3 w - e6 0 1", "4k3/4n3/8/3Pp3/8/8/8/4K3 w - - 0 1"},
      // no pawn beside, white to move
      {"4k3/8/8/4p3/8/8/8/4K3 w - e6 0 1", "4k3/8/8/4p3/8/8/8/4K3 w - - 0 1"},
      // no pawn beside, black to move
      {"4k3/8/8/8/3P4/8/8/4K3 b - d3 0 1", "4k3/8/8/8/3P4/8/8/4K3 b - - 0 1"},
      // pawn beside has the wrong color
      {"4k3/8/8/3pp3/8/8/8/4K3 w - e6 0 1", "4k3/8/8/3pp3/8/8/8/4K3 w - - 0 1"},
      // pawn on the far edge of the next rank, a-file
      {"4k3/8/8/p7/7P/8/8/4K3 w - a6 0 1", "4k3/8/8/p7/7P/8/8/4K3 w - - 0 1"},
      // pawn on the far edge of the previous rank, h-file
      {"4k3/8/8/p7/7P/8/8/4K3 b - h3 0 1", "4k3/8/8/p7/7P/8/8/4K3 b - - 0 1"},
  };
  for (const auto &c : cases) {
    Board board;
    ASSERT_TRUE(board.load_fen(c[0])) << c[0];
    EXPECT_EQ(board.to_fen(), c[1]) << c[0];
  }
}

TEST(BoardFen, DropsImpossibleCastling) {
  const std::string cases[][2] = {
      // no rooks
      {"4k3/8/8/8/8/8/8/4K3 w KQkq - 0 1", "4k3/8/8/8/8/8/8/4K3 w - - 0 1"},
      // only the h1 rook
      {"4k3/8/8/8/8/8/8/4K2R w KQ - 0 1", "4k3/8/8/8/8/8/8/4K2R w K - 0 1"},
      // only the a8 rook
      {"r3k3/8/8/8/8/8/8/4K3 w kq - 0 1", "r3k3/8/8/8/8/8/8/4K3 w q - 0 1"},
      // white king off e1
      {"r3k2r/8/8/8/8/8/8/R4K1R w KQkq - 0 1", "r3k2r/8/8/8/8/8/8/R4K1R w kq - 0 1"},
      // black king off e8
      {"r4k1r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", "r4k1r/8/8/8/8/8/8/R3K2R w KQ - 0 1"},
      // knight on the rook square
      {"4k3/8/8/8/8/8/8/4K2N w K - 0 1", "4k3/8/8/8/8/8/8/4K2N w - - 0 1"},
      // black rook on the white rook square
      {"4k3/8/8/8/8/8/8/4K2r w K - 0 1", "4k3/8/8/8/8/8/8/4K2r w - - 0 1"},
  };
  for (const auto &c : cases) {
    Board board;
    ASSERT_TRUE(board.load_fen(c[0])) << c[0];
    EXPECT_EQ(board.to_fen(), c[1]) << c[0];
  }
}

TEST(BoardFen, SecondLoadReplacesFirst) {
  Board board;

  ASSERT_TRUE(board.load_fen("rnbqkbnr/ppp1pppp/8/8/3pP3/8/PPPP1PPP/RNBQKBNR b KQkq e3 5 9"));
  ASSERT_TRUE(board.load_fen("4k3/8/8/8/8/8/8/4K3 w - - 0 1"));
  EXPECT_EQ(board.to_fen(), "4k3/8/8/8/8/8/8/4K3 w - - 0 1");
}

TEST(BoardFen, RejectsWrongFieldCount) {
  const std::string fens[] = {
      "",                                    // no fields
      "   \t ",                              // whitespace only
      "4k3/8/8/8/8/8/8/4K3",                 // 1 field
      "4k3/8/8/8/8/8/8/4K3 w",               // 2 fields
      "4k3/8/8/8/8/8/8/4K3 w -",             // 3 fields
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1 0",     // 7 fields, number
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1 extra", // 7 fields, word
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsBadRankCount) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/4K3 w - - 0 1",     // 7 ranks
      "4k3/8/8/8/8/8/8/8/4K3 w - - 0 1", // 9 ranks, extra in the middle
      "4k3/8/8/8/8/8/8/4K3/8 w - - 0 1", // 9 ranks, extra after rank 1
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsRankWithWrongSquareTotal) {
  const std::string fens[] = {
      "4k3/7/8/8/8/8/8/4K3 w - - 0 1",         // 7 squares, one digit
      "4k3/43/8/8/8/8/8/4K3 w - - 0 1",        // 7 squares, two digits
      "4k3/ppppppp/8/8/8/8/8/4K3 w - - 0 1",   // 7 squares, pieces only
      "4k2/8/8/8/8/8/8/4K3 w - - 0 1",         // 7 squares on rank 8
      "4k3/8/8/8/8/8/8/4K2 w - - 0 1",         // 7 squares on rank 1
      "4k3/63/8/8/8/8/8/4K3 w - - 0 1",        // 9 squares, two digits
      "4k3/ppppppppp/8/8/8/8/8/4K3 w - - 0 1", // 9 squares, pieces only
      "4k3/8p/8/8/8/8/8/4K3 w - - 0 1",        // piece after a full rank
      "4k4/8/8/8/8/8/8/4K3 w - - 0 1",         // 9 squares on rank 8
      "4k3/8/8/8/8/8/8/4K4 w - - 0 1",         // 9 squares on rank 1
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsEmptyRank) {
  const std::string fens[] = {
      "4k3//8/8/8/8/8/4K3 w - - 0 1",   // empty rank in the middle
      "/4k3/8/8/8/8/8/4K3 w - - 0 1",   // empty rank 8, leading slash
      "4k3/8/8/8/8/8/4K3/ w - - 0 1",   // empty rank 1, trailing slash
      "/4k3/8/8/8/8/8/8/4K3 w - - 0 1", // leading slash before 8 ranks
      "4k3/8/8/8/8/8/8/4K3/ w - - 0 1", // trailing slash after 8 ranks
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsDigitsZeroAndNine) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/04K3 w - - 0 1", // 0 at the start of a rank
      "4k3/8/8/8/8/8/8/4K30 w - - 0 1", // 0 at the end of a rank
      "4k3/08/8/8/8/8/8/4K3 w - - 0 1", // 0 before an 8
      "4k3/9/8/8/8/8/8/4K3 w - - 0 1",  // 9
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsUnknownPieceLetters) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4K2X w - - 0 1",    // X
      "4k3/8/8/8/8/8/8/4K2x w - - 0 1",    // x
      "4k2e/8/8/8/8/8/8/4K3 w - - 0 1",    // file letter
      "4k2w/8/8/8/8/8/8/4K3 w - - 0 1",    // side letter
      "4k3/8/8/8/8/8/8/4K2. w - - 0 1",    // punctuation
      "4k3/8/8/8/8/8/8/4K2\xff w - - 0 1", // non-ASCII byte
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsWrongKingCount) {
  const std::string fens[] = {
      "8/8/8/8/8/8/8/8 w - - 0 1",      // no kings
      "4k3/8/8/8/8/8/8/8 w - - 0 1",    // no white king
      "8/8/8/8/8/8/8/4K3 w - - 0 1",    // no black king
      "4k3/8/8/8/8/8/8/K3K3 w - - 0 1", // two white kings
      "k3k3/8/8/8/8/8/8/4K3 w - - 0 1", // two black kings
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsPawnsOnBackRanks) {
  const std::string fens[] = {
      "P3k3/8/8/8/8/8/8/4K3 w - - 0 1", // white pawn on rank 8
      "p3k3/8/8/8/8/8/8/4K3 w - - 0 1", // black pawn on rank 8
      "4k3/8/8/8/8/8/8/P3K3 w - - 0 1", // white pawn on rank 1
      "4k3/8/8/8/8/8/8/p3K3 w - - 0 1", // black pawn on rank 1
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsSideNotToMoveInCheck) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4RK2 w - - 0 1",  // white rook on the file
      "R3k3/8/8/8/8/8/8/4K3 w - - 0 1",  // white rook on the rank
      "4k3/8/8/8/B7/8/8/4K3 w - - 0 1",  // white bishop
      "4k3/8/8/8/4Q3/8/8/4K3 w - - 0 1", // white queen
      "4k3/8/5N2/8/8/8/8/4K3 w - - 0 1", // white knight
      "4k3/3P4/8/8/8/8/8/4K3 w - - 0 1", // white pawn
      "8/8/8/8/8/8/4k3/4K3 w - - 0 1",   // kings next to each other
      "4k3/8/8/8/8/8/8/r3K3 b - - 0 1",  // black rook
      "4k3/8/8/8/1b6/8/8/4K3 b - - 0 1", // black bishop
      "4k3/8/8/8/7q/8/8/4K3 b - - 0 1",  // black queen
      "4k3/8/8/8/8/3n4/8/4K3 b - - 0 1", // black knight
      "4k3/8/8/8/8/8/3p4/4K3 b - - 0 1", // black pawn
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsBadSideToMove) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4K3 W - - 0 1",     // uppercase w
      "4k3/8/8/8/8/8/8/4K3 B - - 0 1",     // uppercase b
      "4k3/8/8/8/8/8/8/4K3 wb - - 0 1",    // two letters
      "4k3/8/8/8/8/8/8/4K3 white - - 0 1", // word
      "4k3/8/8/8/8/8/8/4K3 x - - 0 1",     // unknown letter
      "4k3/8/8/8/8/8/8/4K3 - - - 0 1",     // dash
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsBadCastling) {
  const std::string fens[] = {
      "r3k2r/8/8/8/8/8/8/R3K2R w x - 0 1",     // unknown letter
      "r3k2r/8/8/8/8/8/8/R3K2R w KQkqx - 0 1", // unknown letter after valid ones
      "r3k2r/8/8/8/8/8/8/R3K2R w 1 - 0 1",     // digit
      "r3k2r/8/8/8/8/8/8/R3K2R w -K - 0 1",    // dash then letter
      "r3k2r/8/8/8/8/8/8/R3K2R w K- - 0 1",    // letter then dash
      "r3k2r/8/8/8/8/8/8/R3K2R w K-Q - 0 1",   // dash between letters
      "r3k2r/8/8/8/8/8/8/R3K2R w -- - 0 1",    // two dashes
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsEnPassantOnWrongRank) {
  const std::string fens[] = {
      "4k3/8/8/8/4P3/8/8/4K3 w - e3 0 1", // rank 3 with white to move
      "4k3/8/8/4p3/8/8/8/4K3 b - e6 0 1", // rank 6 with black to move
      "4k3/8/8/8/8/8/8/4K3 w - e4 0 1",   // rank 4
      "4k3/8/8/8/8/8/8/4K3 b - e5 0 1",   // rank 5
      "4k3/8/8/8/8/8/8/4K3 w - e1 0 1",   // rank 1
      "4k3/8/8/8/8/8/8/4K3 b - e8 0 1",   // rank 8
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsMalformedEnPassant) {
  const std::string fens[] = {
      "4k3/8/8/4p3/8/8/8/4K3 w - E6 0 1",  // uppercase file
      "4k3/8/8/4p3/8/8/8/4K3 w - i6 0 1",  // file past h
      "4k3/8/8/4p3/8/8/8/4K3 w - 6 0 1",   // missing file
      "4k3/8/8/4p3/8/8/8/4K3 w - e 0 1",   // missing rank
      "4k3/8/8/4p3/8/8/8/4K3 w - 6e 0 1",  // reversed
      "4k3/8/8/4p3/8/8/8/4K3 w - e66 0 1", // extra digit
      "4k3/8/8/4p3/8/8/8/4K3 w - ee6 0 1", // extra letter
      "4k3/8/8/4p3/8/8/8/4K3 w - e6x 0 1", // trailing junk
      "4k3/8/8/4p3/8/8/8/4K3 w - e- 0 1",  // letter then dash
      "4k3/8/8/4p3/8/8/8/4K3 w - -6 0 1",  // dash then digit
      "4k3/8/8/4p3/8/8/8/4K3 w - -- 0 1",  // two dashes
      "4k3/8/8/4p3/8/8/8/4K3 w - e0 0 1",  // rank 0
      "4k3/8/8/4p3/8/8/8/4K3 w - e9 0 1",  // rank 9
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsBadHalfmoveClock) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4K3 w - - x 1",                    // letter
      "4k3/8/8/8/8/8/8/4K3 w - - 0a 1",                   // trailing junk
      "4k3/8/8/8/8/8/8/4K3 w - - a0 1",                   // leading junk
      "4k3/8/8/8/8/8/8/4K3 w - - -1 1",                   // negative
      "4k3/8/8/8/8/8/8/4K3 w - - 1.5 1",                  // decimal point
      "4k3/8/8/8/8/8/8/4K3 w - - 1e3 1",                  // exponent
      "4k3/8/8/8/8/8/8/4K3 w - - 0x10 1",                 // hex prefix
      "4k3/8/8/8/8/8/8/4K3 w - - - 1",                    // dash
      "4k3/8/8/8/8/8/8/4K3 w - - 2147483648 1",           // int max + 1
      "4k3/8/8/8/8/8/8/4K3 w - - 99999999999999999999 1", // far past int
      "4k3/8/8/8/8/8/8/4K3 w - - 0a",                     // trailing junk, last field
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, RejectsBadFullmoveCounter) {
  const std::string fens[] = {
      "4k3/8/8/8/8/8/8/4K3 w - - 0 x",                    // letter
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1a",                   // trailing junk
      "4k3/8/8/8/8/8/8/4K3 w - - 0 a1",                   // leading junk
      "4k3/8/8/8/8/8/8/4K3 w - - 0 -1",                   // negative
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1.0",                  // decimal point
      "4k3/8/8/8/8/8/8/4K3 w - - 0 1e3",                  // exponent
      "4k3/8/8/8/8/8/8/4K3 w - - 0 0x10",                 // hex prefix
      "4k3/8/8/8/8/8/8/4K3 w - - 0 -",                    // dash
      "4k3/8/8/8/8/8/8/4K3 w - - 0 2147483648",           // int max + 1
      "4k3/8/8/8/8/8/8/4K3 w - - 0 99999999999999999999", // far past int
  };
  for (const std::string &fen : fens) {
    Board board;
    EXPECT_FALSE(board.load_fen(fen)) << fen;
  }
}

TEST(BoardFen, FailedLoadLeavesBoardUnchanged) {
  Board board;

  ASSERT_TRUE(board.load_fen(START_FEN));
  EXPECT_FALSE(board.load_fen("4k3/8/8/8/8/8/8/4K3 x - - 0 1"));
  EXPECT_EQ(board.to_fen(), START_FEN);
  EXPECT_FALSE(board.load_fen("4k3/8/8/8/8/8/8/8 w - - 0 1"));
  EXPECT_EQ(board.to_fen(), START_FEN);
}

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

  ASSERT_TRUE(board.load_fen("7k/8/8/8/8/8/8/K7 w - - 0 1"));
  EXPECT_TRUE(board.is_square_attacked(9, WHITE));   // b2 by king a1
  EXPECT_FALSE(board.is_square_attacked(7, WHITE));  // h1
  EXPECT_TRUE(board.is_square_attacked(54, BLACK));  // g7 by king h8
  EXPECT_FALSE(board.is_square_attacked(56, BLACK)); // a8
}
