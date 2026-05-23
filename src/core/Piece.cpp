#include "core/Piece.h"

Piece::Piece() : type(PieceType::NONE), color(Color::NONE), alive(false) {}

Piece::Piece(PieceType type, Color color) : type(type), color(color), alive(true) {}

char Piece::symbol() const {
    if (!alive || color == Color::NONE) return ' ';
    switch (type) {
        case PieceType::KING:    return color == Color::RED ? 'K' : 'k';
        case PieceType::ADVISOR: return color == Color::RED ? 'A' : 'a';
        case PieceType::BISHOP:  return color == Color::RED ? 'B' : 'b';
        case PieceType::KNIGHT:  return color == Color::RED ? 'N' : 'n';
        case PieceType::ROOK:    return color == Color::RED ? 'R' : 'r';
        case PieceType::CANNON:  return color == Color::RED ? 'C' : 'c';
        case PieceType::PAWN:    return color == Color::RED ? 'P' : 'p';
        default: return '?';
    }
}

std::string Piece::chineseSymbol() const {
    if (!alive || color == Color::NONE) return "  ";
    static const char* RED_NAMES[]   = {"帅", "仕", "相", "馬", "車", "炮", "兵"};
    static const char* BLACK_NAMES[] = {"将", "士", "象", "马", "车", "砲", "卒"};
    int idx = static_cast<int>(type);
    if (color == Color::RED) return RED_NAMES[idx];
    return BLACK_NAMES[idx];
}

std::string Piece::name() const {
    if (!alive) return "None";
    const char* names[] = {"King", "Advisor", "Bishop", "Knight", "Rook", "Cannon", "Pawn"};
    std::string prefix = (color == Color::RED) ? "Red " : "Black ";
    return prefix + names[static_cast<int>(type)];
}

bool Piece::isRed() const {
    return color == Color::RED;
}
