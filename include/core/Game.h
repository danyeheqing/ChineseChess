#pragma once

#include "core/Board.h"
#include "core/Move.h"
#include <vector>
#include <string>

class Game {
public:
    Board board;
    Color currentTurn;
    std::vector<Move> history;

    Game();
    void switchTurn();
    bool makeMove(Position from, Position to);
    void undoLastMove();
    bool isGameOver() const;
    Color getWinner() const;
    int moveCount() const;

    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
};
