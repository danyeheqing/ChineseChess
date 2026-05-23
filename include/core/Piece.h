#pragma once

#include "utils/Types.h"
#include <string>

class Piece {
public:
    PieceType type;
    Color color;
    bool alive;

    Piece();
    Piece(PieceType type, Color color);

    char symbol() const;
    std::string chineseSymbol() const;
    std::string name() const;
    bool isRed() const;
};
