#pragma once

#include <cstdint>
#include <string>

using Piece = uint8_t;
constexpr Piece EMPTY = 0;
constexpr int NO_SQ = -1;

enum Color : uint8_t { WHITE = 0, BLACK = 1 };

enum PieceType : uint8_t { NO_TYPE = 0, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

constexpr Piece make_piece(Color c, PieceType t) { return static_cast<Piece>(t | (c << 3)); }

constexpr PieceType type_of(Piece p) { return static_cast<PieceType>(p & 0x7); }

constexpr Color color_of(Piece p) { return static_cast<Color>(p >> 3); }

constexpr Color opposite_of(Color c) { return c == Color::WHITE ? Color::BLACK : Color::WHITE; }

enum CastlingRight : uint8_t {
  CASTLE_WK = 8,
  CASTLE_WQ = 4,
  CASTLE_BK = 2,
  CASTLE_BQ = 1,
};

inline const std::string START_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
