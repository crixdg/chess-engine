#include "board.h"

#include "move.h"
#include "types.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr int A1 = 0, E1 = 4, H1 = 7, A8 = 56, E8 = 60, H8 = 63;
constexpr int KNIGHT_DIRS[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                   {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};
constexpr int ORTHO_DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
constexpr int DIAG_DIRS[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
constexpr int PIECE_VALUES[7] = {0, 100, 320, 330, 500, 900, 0};

Piece piece_from_char(char c) {
  char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
  Color color = (upper == c) ? Color::WHITE : Color::BLACK;
  PieceType type;
  switch (upper) {
  case 'K':
    type = PieceType::KING;
    break;
  case 'Q':
    type = PieceType::QUEEN;
    break;
  case 'R':
    type = PieceType::ROOK;
    break;
  case 'B':
    type = PieceType::BISHOP;
    break;
  case 'N':
    type = PieceType::KNIGHT;
    break;
  case 'P':
    type = PieceType::PAWN;
    break;
  default:
    return EMPTY;
  }
  return make_piece(color, type);
}

char piece_to_char(Piece p) {
  if (p == EMPTY) {
    return '-';
  }
  char type;
  switch (type_of(p)) {
  case PieceType::KING:
    type = 'K';
    break;
  case PieceType::QUEEN:
    type = 'Q';
    break;
  case PieceType::ROOK:
    type = 'R';
    break;
  case PieceType::BISHOP:
    type = 'B';
    break;
  case PieceType::KNIGHT:
    type = 'N';
    break;
  case PieceType::PAWN:
    type = 'P';
    break;
  default:
    return '-';
  }
  return (color_of(p) == Color::WHITE)
             ? type
             : static_cast<char>(std::tolower(static_cast<unsigned char>(type)));
}

} // namespace

bool Board::is_square_attacked(int sq, Color by) const {
  return is_attacked_by_pawn(sq, by) || is_attacked_by_knight(sq, by) || is_attacked_by_ray(sq, by);
}

bool Board::is_attacked_by_pawn(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece attacker = make_piece(by, PieceType::PAWN);
  if (by == Color::WHITE) {
    return rank > 0 &&
           ((file > 0 && squares[sq - 9] == attacker) || (file < 7 && squares[sq - 7] == attacker));
  }
  return rank < 7 &&
         ((file > 0 && squares[sq + 7] == attacker) || (file < 7 && squares[sq + 9] == attacker));
}

bool Board::is_attacked_by_knight(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece attacker = make_piece(by, PieceType::KNIGHT);
  for (auto &[dr, df] : KNIGHT_DIRS) {
    int r = rank + dr, f = file + df;
    if (r < 0 || r >= 8 || f < 0 || f >= 8) {
      continue;
    }
    if (squares[r * 8 + f] == attacker) {
      return true;
    }
  }
  return false;
}

bool Board::is_attacked_by_ray(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece queen_attacker = make_piece(by, PieceType::QUEEN);
  Piece king_attacker = make_piece(by, PieceType::KING);
  auto attacked_along = [&](const int (&dirs)[4][2], Piece slide_attacker) {
    for (auto &[dr, df] : dirs) {
      int r = rank + dr, f = file + df;
      for (int step = 1; r >= 0 && r < 8 && f >= 0 && f < 8; ++step, r += dr, f += df) {
        Piece p = squares[r * 8 + f];
        if (p == EMPTY) {
          continue;
        }
        if (p == slide_attacker || p == queen_attacker || (step == 1 && p == king_attacker)) {
          return true;
        }
        break;
      }
    }
    return false;
  };
  return attacked_along(ORTHO_DIRS, make_piece(by, PieceType::ROOK)) ||
         attacked_along(DIAG_DIRS, make_piece(by, PieceType::BISHOP));
}

void Board::generate_moves(std::vector<Move> &out) const {
  out.clear();
  for (int sq = 0; sq < 64; ++sq) {
    Piece p = squares[sq];
    if (p == EMPTY || color_of(p) != side_to_move) {
      continue;
    }
    switch (type_of(p)) {
    case PieceType::PAWN:
      generate_pawn_moves(sq, out);
      break;
    case PieceType::KNIGHT:
      generate_knight_moves(sq, out);
      break;
    case PieceType::BISHOP:
      generate_sliding_moves(sq, DIAG_DIRS, out);
      break;
    case PieceType::ROOK:
      generate_sliding_moves(sq, ORTHO_DIRS, out);
      break;
    case PieceType::QUEEN:
      generate_sliding_moves(sq, DIAG_DIRS, out);
      generate_sliding_moves(sq, ORTHO_DIRS, out);
      break;
    case PieceType::KING:
      generate_king_moves(sq, out);
      break;
    case PieceType::NO_TYPE:
      break;
    }
  }
}

void Board::generate_pawn_moves(int sq, std::vector<Move> &out) const {
  int rank = sq / 8, file = sq % 8;
  int forward = (side_to_move == Color::WHITE) ? 1 : -1;
  int start_rank = (side_to_move == Color::WHITE) ? 1 : 6;
  int promotion_rank = (side_to_move == Color::WHITE) ? 7 : 0;

  auto add_moves = [&](int to_sq) {
    if (rank + forward == promotion_rank) {
      out.push_back(Move(sq, to_sq, PieceType::QUEEN));
      out.push_back(Move(sq, to_sq, PieceType::ROOK));
      out.push_back(Move(sq, to_sq, PieceType::BISHOP));
      out.push_back(Move(sq, to_sq, PieceType::KNIGHT));
    } else {
      out.push_back(Move(sq, to_sq));
    }
  };

  int forward_sq = sq + forward * 8;
  if (squares[forward_sq] == EMPTY) {
    add_moves(forward_sq);
    if (rank == start_rank) {
      int double_forward_sq = sq + forward * 16;
      if (squares[double_forward_sq] == EMPTY) {
        out.push_back(Move(sq, double_forward_sq));
      }
    }
  }

  for (int df : {-1, 1}) {
    int f = file + df;
    if (f < 0 || f >= 8) {
      continue;
    }
    int capture_sq = forward_sq + df;
    Piece target = squares[capture_sq];
    if (target != EMPTY && color_of(target) != side_to_move) {
      add_moves(capture_sq);
    } else if (capture_sq == ep_square) {
      out.push_back(Move(sq, capture_sq));
    }
  }
}

void Board::generate_knight_moves(int sq, std::vector<Move> &out) const {
  int rank = sq / 8, file = sq % 8;
  for (auto &[dr, df] : KNIGHT_DIRS) {
    int r = rank + dr, f = file + df;
    if (r < 0 || r >= 8 || f < 0 || f >= 8) {
      continue;
    }
    int to_sq = r * 8 + f;
    Piece target = squares[to_sq];
    if (target == EMPTY || color_of(target) != side_to_move) {
      out.push_back(Move(sq, to_sq));
    }
  }
}

void Board::generate_sliding_moves(int sq, std::span<const int[2]> dirs,
                                   std::vector<Move> &out) const {
  int rank = sq / 8, file = sq % 8;
  for (auto &[dr, df] : dirs) {
    int r = rank + dr, f = file + df;
    for (; r >= 0 && r < 8 && f >= 0 && f < 8; r += dr, f += df) {
      int to_sq = r * 8 + f;
      Piece target = squares[to_sq];
      if (target == EMPTY) {
        out.push_back(Move(sq, to_sq));
      } else {
        if (color_of(target) != side_to_move) {
          out.push_back(Move(sq, to_sq));
        }
        break;
      }
    }
  }
}

void Board::generate_king_moves(int sq, std::vector<Move> &out) const {
  int rank = sq / 8, file = sq % 8;
  for (auto &[dr, df] : std::views::concat(ORTHO_DIRS, DIAG_DIRS)) {
    int r = rank + dr, f = file + df;
    if (r < 0 || r >= 8 || f < 0 || f >= 8) {
      continue;
    }
    int to_sq = r * 8 + f;
    Piece target = squares[to_sq];
    if (target == EMPTY || color_of(target) != side_to_move) {
      out.push_back(Move(sq, to_sq));
    }
  }

  Color them = opposite_of(side_to_move);
  CastlingRight king_side = (side_to_move == Color::WHITE) ? CASTLE_WK : CASTLE_BK;
  CastlingRight queen_side = (side_to_move == Color::WHITE) ? CASTLE_WQ : CASTLE_BQ;
  if (!(castling_rights & (king_side | queen_side)) || is_square_attacked(sq, them)) {
    return;
  }

  if ((castling_rights & king_side) && squares[sq + 1] == EMPTY && squares[sq + 2] == EMPTY &&
      !is_square_attacked(sq + 1, them)) {
    out.push_back(Move(sq, sq + 2));
  }
  if ((castling_rights & queen_side) && squares[sq - 1] == EMPTY && squares[sq - 2] == EMPTY &&
      squares[sq - 3] == EMPTY && !is_square_attacked(sq - 1, them)) {
    out.push_back(Move(sq, sq - 2));
  }
}

void Board::generate_legal_moves(std::vector<Move> &out) const {
  generate_moves(out);
  out.erase(std::remove_if(out.begin(), out.end(),
                           [this](const Move &m) {
                             Board next = make_move(m);
                             return next.is_square_attacked(next.king_squares[side_to_move],
                                                            next.side_to_move);
                           }),
            out.end());
}

Board Board::make_move(Move m) const {
  Board b = *this;
  Piece p = squares[m.from_sq];

  b.squares[m.to_sq] = p;
  b.squares[m.from_sq] = EMPTY;

  b.ep_square = NO_SQ;
  int forward = (side_to_move == Color::WHITE) ? 1 : -1;
  if (type_of(p) == PieceType::PAWN) {
    if (m.to_sq == ep_square) {
      int ep_capture_sq = m.to_sq - forward * 8;
      b.squares[ep_capture_sq] = EMPTY;
    } else if (m.to_sq - m.from_sq == forward * 16) {
      int file = m.to_sq % 8;
      Piece enemy_pawn = make_piece(opposite_of(side_to_move), PieceType::PAWN);
      if ((file > 0 && squares[m.to_sq - 1] == enemy_pawn) ||
          (file < 7 && squares[m.to_sq + 1] == enemy_pawn)) {
        b.ep_square = m.from_sq + forward * 8;
      }
    } else if (m.promotion_type != PieceType::NO_TYPE) {
      b.squares[m.to_sq] = make_piece(side_to_move, m.promotion_type);
    }
  }

  if (type_of(p) == PieceType::KING) {
    b.king_squares[side_to_move] = m.to_sq;
    if (m.to_sq - m.from_sq == 2) {
      b.squares[m.from_sq + 1] = squares[m.from_sq + 3];
      b.squares[m.from_sq + 3] = EMPTY;
    } else if (m.from_sq - m.to_sq == 2) {
      b.squares[m.from_sq - 1] = squares[m.from_sq - 4];
      b.squares[m.from_sq - 4] = EMPTY;
    }
  }

  for (int sq : {m.from_sq, m.to_sq}) {
    switch (sq) {
    case E1:
      b.castling_rights &= static_cast<uint8_t>(~(CASTLE_WK | CASTLE_WQ));
      break;
    case H1:
      b.castling_rights &= static_cast<uint8_t>(~CASTLE_WK);
      break;
    case A1:
      b.castling_rights &= static_cast<uint8_t>(~CASTLE_WQ);
      break;
    case E8:
      b.castling_rights &= static_cast<uint8_t>(~(CASTLE_BK | CASTLE_BQ));
      break;
    case H8:
      b.castling_rights &= static_cast<uint8_t>(~CASTLE_BK);
      break;
    case A8:
      b.castling_rights &= static_cast<uint8_t>(~CASTLE_BQ);
      break;
    }
  }

  if (type_of(p) == PieceType::PAWN || squares[m.to_sq] != EMPTY) {
    b.halfmove_clock = 0;
  } else {
    ++b.halfmove_clock;
  }
  if (side_to_move == Color::BLACK) {
    ++b.fullmove_counter;
  }
  b.side_to_move = opposite_of(side_to_move);

  return b;
}

uint64_t Board::perft(int depth) const {
  if (depth == 0) {
    return 1;
  }
  std::vector<Move> moves;
  generate_legal_moves(moves);
  if (depth == 1) {
    return moves.size();
  }
  uint64_t nodes = 0;
  for (Move m : moves) {
    nodes += make_move(m).perft(depth - 1);
  }
  return nodes;
}

int Board::evaluate() const {
  int score = 0;
  for (Piece p : squares) {
    if (p == EMPTY) {
      continue;
    }
    int value = PIECE_VALUES[type_of(p)];
    score += (color_of(p) == side_to_move) ? value : -value;
  }
  return score;
}

bool Board::load_fen(const std::string &fen) {
  std::istringstream in(fen);

  std::string placement, side, castling, ep;
  int hmvc = 0, fmvc = 1;

  if (!(in >> placement >> side >> castling >> ep)) {
    return false;
  }

  if (!(in >> std::ws).eof() && !(in >> hmvc)) {
    return false;
  }
  if (!(in >> std::ws).eof() && !(in >> fmvc)) {
    return false;
  }
  if (!(in >> std::ws).eof()) {
    return false;
  }

  if (side != "w" && side != "b") {
    return false;
  }

  if (castling != "-" && castling.find_first_not_of("KQkq") != std::string::npos) {
    return false;
  }

  if (ep != "-" &&
      (ep.size() != 2 || !(ep[0] >= 'a' && ep[0] <= 'h') || (ep[1] != '3' && ep[1] != '6'))) {
    return false;
  }
  if (ep != "-" && (ep[1] == '3') != (side == "b")) {
    return false;
  }

  if (hmvc < 0 || fmvc < 0) {
    return false;
  }

  Board b;

  int cnt_white_kings = 0, cnt_black_kings = 0;
  int file = 0, rank = 7;
  for (char c : placement) {
    if (c == '/') {
      if (file != 8 || rank == 0) {
        return false;
      }
      --rank, file = 0;
    } else if (c >= '1' && c <= '8') {
      file += c - '0';
      if (file > 8) {
        return false;
      }
    } else {
      Piece p = piece_from_char(c);
      if (p == EMPTY || file > 7) {
        return false;
      }
      if (type_of(p) == PieceType::PAWN && (rank == 0 || rank == 7)) {
        return false;
      }
      int sq = rank * 8 + file;
      b.squares[sq] = p;
      if (type_of(p) == PieceType::KING) {
        if (color_of(p) == Color::WHITE) {
          ++cnt_white_kings;
          b.king_squares[Color::WHITE] = sq;
        } else {
          ++cnt_black_kings;
          b.king_squares[Color::BLACK] = sq;
        }
      }
      ++file;
    }
  }
  if (file != 8 || rank != 0) {
    return false;
  }
  if (cnt_white_kings != 1 || cnt_black_kings != 1) {
    return false;
  }

  b.side_to_move = (side == "w") ? Color::WHITE : Color::BLACK;
  if (b.is_square_attacked(b.king_squares[opposite_of(b.side_to_move)], b.side_to_move)) {
    return false;
  }

  for (char c : castling) {
    switch (c) {
    case 'K':
      if (b.squares[E1] == make_piece(Color::WHITE, PieceType::KING) &&
          b.squares[H1] == make_piece(Color::WHITE, PieceType::ROOK)) {
        b.castling_rights |= CASTLE_WK;
      }
      break;
    case 'Q':
      if (b.squares[E1] == make_piece(Color::WHITE, PieceType::KING) &&
          b.squares[A1] == make_piece(Color::WHITE, PieceType::ROOK)) {
        b.castling_rights |= CASTLE_WQ;
      }
      break;
    case 'k':
      if (b.squares[E8] == make_piece(Color::BLACK, PieceType::KING) &&
          b.squares[H8] == make_piece(Color::BLACK, PieceType::ROOK)) {
        b.castling_rights |= CASTLE_BK;
      }
      break;
    case 'q':
      if (b.squares[E8] == make_piece(Color::BLACK, PieceType::KING) &&
          b.squares[A8] == make_piece(Color::BLACK, PieceType::ROOK)) {
        b.castling_rights |= CASTLE_BQ;
      }
      break;
    }
  }

  if (ep != "-") {
    int sq = (ep[1] - '1') * 8 + (ep[0] - 'a'), ep_file = ep[0] - 'a';
    Color side_just_moved = (ep[1] == '3') ? Color::WHITE : Color::BLACK;
    int above_sq = sq + (side_just_moved == Color::WHITE ? 8 : -8);
    int behind_sq = sq - (side_just_moved == Color::WHITE ? 8 : -8);
    Piece capturer = make_piece(opposite_of(side_just_moved), PieceType::PAWN);
    if (b.squares[above_sq] == make_piece(side_just_moved, PieceType::PAWN) &&
        b.squares[sq] == EMPTY && b.squares[behind_sq] == EMPTY &&
        ((ep_file > 0 && b.squares[above_sq - 1] == capturer) ||
         (ep_file < 7 && b.squares[above_sq + 1] == capturer))) {
      b.ep_square = sq;
    }
  }

  b.halfmove_clock = hmvc;
  b.fullmove_counter = std::max(fmvc, 1);

  *this = b;
  return true;
}

std::string Board::to_fen() const {
  std::string s;

  for (int rank = 7; rank >= 0; --rank) {
    int cnt_empty = 0;
    for (int file = 0; file < 8; ++file) {
      int sq = rank * 8 + file;
      Piece p = squares[sq];
      if (p == EMPTY) {
        ++cnt_empty;
      } else {
        if (cnt_empty > 0) {
          s.push_back(static_cast<char>(cnt_empty + '0'));
          cnt_empty = 0;
        }
        s.push_back(piece_to_char(p));
      }
    }
    if (cnt_empty > 0) {
      s.push_back(static_cast<char>(cnt_empty + '0'));
    }
    if (rank > 0) {
      s.push_back('/');
    }
  }

  s.push_back(' ');
  s.push_back((side_to_move == Color::WHITE) ? 'w' : 'b');

  s.push_back(' ');
  if (castling_rights == 0) {
    s.push_back('-');
  } else {
    if (castling_rights & CASTLE_WK) {
      s.push_back('K');
    }
    if (castling_rights & CASTLE_WQ) {
      s.push_back('Q');
    }
    if (castling_rights & CASTLE_BK) {
      s.push_back('k');
    }
    if (castling_rights & CASTLE_BQ) {
      s.push_back('q');
    }
  }

  s.push_back(' ');
  if (ep_square == NO_SQ) {
    s.push_back('-');
  } else {
    s.push_back(static_cast<char>(ep_square % 8 + 'a'));
    s.push_back(static_cast<char>(ep_square / 8 + '1'));
  }

  s.push_back(' ');
  s += std::to_string(halfmove_clock);
  s.push_back(' ');
  s += std::to_string(fullmove_counter);

  return s;
}

void Board::print() const {
  static const std::string display_line = [] {
    std::string s;
    for (int i = 0; i < 17; ++i) {
      s += "\u2500";
    }
    return s;
  }();
  std::cout << "\u250C" << display_line << "\u2510\n";
  for (int rank = 7; rank >= 0; --rank) {
    std::cout << "\u2502 ";
    for (int file = 0; file < 8; ++file) {
      int sq = rank * 8 + file;
      std::cout << piece_to_char(squares[sq]) << ' ';
    }
    std::cout << "\u2502\n";
  }
  std::cout << "\u2514" << display_line << "\u2518\n";
}
