#pragma once

#include "types.h"

#include <string>

struct Move {
  int from_sq = NO_SQ, to_sq = NO_SQ;
  PieceType promotion_type = PieceType::NO_TYPE;

  bool operator==(const Move &) const = default;
};

inline std::string to_uci(Move m) {
  std::string s{static_cast<char>(m.from_sq % 8 + 'a'), static_cast<char>(m.from_sq / 8 + '1'),
                static_cast<char>(m.to_sq % 8 + 'a'), static_cast<char>(m.to_sq / 8 + '1')};
  if (m.promotion_type != PieceType::NO_TYPE) {
    s.push_back(" pnbrqk"[m.promotion_type]);
  }
  return s;
}
