#pragma once

#include <array>
#include <cstdint>
#include <string>

enum Color : uint8_t { WHITE = 0, BLACK = 1 };
enum PieceType : uint8_t { NO_TYPE = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

using Piece = uint8_t;
constexpr Piece EMPTY = 0;
constexpr int NO_SQ = -1;

constexpr Piece make_piece(Color c, PieceType t) { return static_cast<Piece>(t | (c << 3)); }
constexpr PieceType type_of(Piece p) { return static_cast<PieceType>(p & 0x7); }
constexpr Color color_of(Piece p) { return static_cast<Color>(p >> 3); }

enum CastlingRight : uint8_t {
  CASTLE_WK = 1,
  CASTLE_WQ = 2,
  CASTLE_BK = 4,
  CASTLE_BQ = 8,
};

inline const std::string START_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

struct Board {
  std::array<Piece, 64> squares{};
  Color side = WHITE;
  uint8_t castling = 0;
  int ep_square = NO_SQ;
  int halfmove = 0, fullmove = 1;

  bool load_fen(const std::string &fen);
  std::string to_fen() const;
  void print() const;
};
