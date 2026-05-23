#pragma once

#include "utils/Types.h"
#include "core/Piece.h"

struct Move {
    Position from;
    Position to;
    Piece captured;
    bool hasCaptured;

    Move() : from{0, 0}, to{0, 0}, hasCaptured(false) {}
    Move(Position from, Position to, const Piece& captured)
        : from(from), to(to), captured(captured), hasCaptured(true) {}
};
