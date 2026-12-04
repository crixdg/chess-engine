#pragma once

#include "types.h"

struct Move {
  int from_sq = NO_SQ, to_sq = NO_SQ;
  PieceType promotion_type = PieceType::NO_TYPE;

  bool operator==(const Move &) const = default;
};
