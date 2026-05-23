#pragma once

#include "core/Piece.h"
#include "core/Move.h"

#define ROWS 10
#define COLS 9

class Board {
public:
    Piece squares[ROWS][COLS];

    Board();
    void init();
    void clear();
    Piece* at(int row, int col);
    const Piece* at(int row, int col) const;
    bool inBounds(int row, int col) const;
    bool inPalace(int row, int col, Color color) const;
    bool inOwnHalf(int row, int col, Color color) const;

    bool isValidMove(Position from, Position to, Color currentTurn) const;
    std::string isValidMoveReason(Position from, Position to, Color currentTurn) const;
    bool isKingFace() const;
    Position findKing(Color color) const;
    bool isInCheck(Color color) const;
    bool isCheckmate(Color color) const;

    void makeMove(const Move& move);
    void undoMove(const Move& move);

    std::string toFEN() const;
    bool fromFEN(const std::string& fen);

private:
    bool canMoveKing(Position from, Position to) const;
    bool canMoveAdvisor(Position from, Position to) const;
    bool canMoveBishop(Position from, Position to) const;
    bool canMoveKnight(Position from, Position to) const;
    bool canMoveRook(Position from, Position to) const;
    bool canMoveCannon(Position from, Position to) const;
    bool canMovePawn(Position from, Position to) const;
};
