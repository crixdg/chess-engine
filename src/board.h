#pragma once

#include <array>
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

struct Board {
  std::array<Piece, 64> squares{};
  std::array<int, 2> king_squares{NO_SQ, NO_SQ};
  Color side_to_move = WHITE;
  uint8_t castling_rights = 0;
  int ep_square = NO_SQ;
  int halfmove_clock = 0, fullmove_counter = 1;

  bool is_square_attacked(int sq, Color by) const;
  bool is_attacked_by_pawn(int sq, Color by) const;
  bool is_attacked_by_knight(int sq, Color by) const;
  bool is_attacked_diagonally(int sq, Color by) const;
  bool is_attacked_orthogonally(int sq, Color by) const;
  bool is_attacked_by_king(int sq, Color by) const;

  bool load_fen(const std::string &fen);
  std::string to_fen() const;
  void print() const;
};
