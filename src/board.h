#pragma once

#include "types.h"

#include <array>
#include <cstdint>
#include <string>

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
  bool is_attacked_by_slider(int sq, Color by) const;

  bool load_fen(const std::string &fen);
  std::string to_fen() const;
  void print() const;
};
