#pragma once

#include "core/Board.h"
#include "utils/Types.h"
#include <string>

class Game;

class Renderer {
public:
    void drawMenu();
    void draw(const Board& board, Color currentTurn, bool inCheck, int moveCount);
    void drawGameOver(Color winner);
    void showMessage(const std::string& msg);
    void showHelp();
    void drawCandidateMoves(const Board& board, Position from, Color currentTurn);
};
