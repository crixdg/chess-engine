#pragma once

#include "move.h"
#include "types.h"

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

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
  bool is_attacked_by_ray(int sq, Color by) const;

  void generate_moves(std::vector<Move> &out) const;
  void generate_pawn_moves(int sq, std::vector<Move> &out) const;
  void generate_knight_moves(int sq, std::vector<Move> &out) const;
  void generate_sliding_moves(int sq, std::span<const int[2]> dirs, std::vector<Move> &out) const;
  void generate_king_moves(int sq, std::vector<Move> &out) const;
  void generate_legal_moves(std::vector<Move> &out) const;
  Board make_move(Move m) const;

  uint64_t perft(int depth) const;

  int evaluate() const;

  bool load_fen(const std::string &fen);
  std::string to_fen() const;
  void print() const;
};
