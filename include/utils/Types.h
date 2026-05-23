#pragma once

enum class PieceType { KING, ADVISOR, BISHOP, KNIGHT, ROOK, CANNON, PAWN, NONE };

enum class Color { RED, BLACK, NONE };

struct Position {
    int row;
    int col;

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};
