#include "board.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool valid_castling_ability(const std::string &s) {
  if (s == "-") {
    return true;
  }
  const std::string order = "KQkq";
  size_t pos = 0;
  for (char c : s) {
    pos = order.find(c, pos);
    if (pos == std::string::npos) {
      return false;
    }
    ++pos;
  }
  return !s.empty();
}

bool valid_ep_target_square(const std::string &s) {
  return s == "-" ||
         ((s.size() == 2) && s[0] >= 'a' && s[0] <= 'h' && (s[1] == '3' || s[1] == '6'));
}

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

bool Board::load_fen(const std::string &fen) {
  std::istringstream in(fen);

  std::string piece_placement, side_to_turn, castling_ability, ep_target_square;
  int halfmove_clock, fullmove_counter;

  if (!(in >> piece_placement >> side_to_turn >> castling_ability >> ep_target_square >>
        halfmove_clock >> fullmove_counter) ||
      !(in >> std::ws).eof()) {
    return false;
  }

  if (side_to_turn != "w" && side_to_turn != "b") {
    return false;
  }

  if (!valid_castling_ability(castling_ability)) {
    return false;
  }

  if (!valid_ep_target_square(ep_target_square)) {
    return false;
  }

  if (halfmove_clock < 0 || fullmove_counter < 1) {
    return false;
  }

  Board b;

  int file = 0, rank = 7;
  for (char c : piece_placement) {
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
      int sq = rank * 8 + file;
      b.squares[sq] = p;
      ++file;
    }
  }
  if (file != 8 || rank != 0) {
    return false;
  }

  b.side = (side_to_turn == "w") ? Color::WHITE : Color::BLACK;

  for (char c : castling_ability) {
    switch (c) {
    case 'K':
      b.castling |= CASTLE_WK;
      break;
    case 'Q':
      b.castling |= CASTLE_WQ;
      break;
    case 'k':
      b.castling |= CASTLE_BK;
      break;
    case 'q':
      b.castling |= CASTLE_BQ;
      break;
    }
  }

  if (ep_target_square != "-") {
    b.ep_square = (ep_target_square[1] - '1') * 8 + (ep_target_square[0] - 'a');
  }

  b.halfmove = halfmove_clock;
  b.fullmove = fullmove_counter;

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
  s.push_back((side == Color::WHITE) ? 'w' : 'b');

  s.push_back(' ');
  if (castling == 0) {
    s.push_back('-');
  } else {
    if (castling & CASTLE_WK) {
      s.push_back('K');
    }
    if (castling & CASTLE_WQ) {
      s.push_back('Q');
    }
    if (castling & CASTLE_BK) {
      s.push_back('k');
    }
    if (castling & CASTLE_BQ) {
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
  s += std::to_string(halfmove);
  s.push_back(' ');
  s += std::to_string(fullmove);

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
