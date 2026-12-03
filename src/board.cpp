#include "board.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace {

const int A1 = 0, E1 = 4, H1 = 7, A8 = 56, E8 = 60, H8 = 63;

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
  return is_attacked_by_pawn(sq, by) || is_attacked_by_knight(sq, by) ||
         is_attacked_diagonally(sq, by) || is_attacked_orthogonally(sq, by) ||
         is_attacked_by_king(sq, by);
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
  static constexpr std::pair<int, int> d[]{{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
                                           {1, -2},  {1, 2},  {2, -1},  {2, 1}};
  for (auto [x, y] : d) {
    if (rank + x >= 0 && rank + x < 8 && file + y >= 0 && file + y < 8) {
      int attacker_sq = (rank + x) * 8 + (file + y);
      if (squares[attacker_sq] == attacker) {
        return true;
      }
    }
  }
  return false;
}

bool Board::is_attacked_diagonally(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece bishop_attacker = make_piece(by, PieceType::BISHOP);
  Piece queen_attacker = make_piece(by, PieceType::QUEEN);
  static constexpr std::pair<int, int> d[]{{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
  for (auto [x, y] : d) {
    for (int i = 1; i < 8; ++i) {
      if (rank + x * i < 0 || rank + x * i >= 8 || file + y * i < 0 || file + y * i >= 8) {
        break;
      }
      int attacker_sq = (rank + x * i) * 8 + (file + y * i);
      if (squares[attacker_sq] == bishop_attacker || squares[attacker_sq] == queen_attacker) {
        return true;
      } else if (squares[attacker_sq] != EMPTY) {
        break;
      }
    }
  }
  return false;
}

bool Board::is_attacked_orthogonally(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece rook_attacker = make_piece(by, PieceType::ROOK);
  Piece queen_attacker = make_piece(by, PieceType::QUEEN);
  static constexpr std::pair<int, int> d[]{{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
  for (auto [x, y] : d) {
    for (int i = 1; i < 8; ++i) {
      if (rank + x * i < 0 || rank + x * i >= 8 || file + y * i < 0 || file + y * i >= 8) {
        break;
      }
      int attacker_sq = (rank + x * i) * 8 + (file + y * i);
      if (squares[attacker_sq] == rook_attacker || squares[attacker_sq] == queen_attacker) {
        return true;
      } else if (squares[attacker_sq] != EMPTY) {
        break;
      }
    }
  }
  return false;
}

bool Board::is_attacked_by_king(int sq, Color by) const {
  int rank = sq / 8, file = sq % 8;
  Piece attacker = make_piece(by, PieceType::KING);
  static constexpr std::pair<int, int> d[]{{-1, 0},  {0, -1}, {1, 0},  {0, 1},
                                           {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
  for (auto [x, y] : d) {
    if (rank + x < 0 || rank + x >= 8 || file + y < 0 || file + y >= 8) {
      continue;
    }
    int attacker_sq = (rank + x) * 8 + (file + y);
    if (squares[attacker_sq] == attacker) {
      return true;
    }
  }
  return false;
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
          s.push_back(cnt_empty + '0');
          cnt_empty = 0;
        }
        s.push_back(piece_to_char(p));
      }
    }
    if (cnt_empty > 0) {
      s.push_back(cnt_empty + '0');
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
    s.push_back(ep_square % 8 + 'a');
    s.push_back(ep_square / 8 + '1');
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
