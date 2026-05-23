#include "core/Game.h"
#include <fstream>

Game::Game() : currentTurn(Color::RED) {}

void Game::switchTurn() {
    currentTurn = (currentTurn == Color::RED) ? Color::BLACK : Color::RED;
}

bool Game::makeMove(Position from, Position to) {
    if (!board.isValidMove(from, to, currentTurn)) return false;
    Piece captured = *board.at(to.row, to.col);
    Move move(from, to, captured);
    board.makeMove(move);
    history.push_back(move);
    switchTurn();
    return true;
}

void Game::undoLastMove() {
    if (history.empty()) return;
    Move last = history.back();
    board.undoMove(last);
    history.pop_back();
    switchTurn();
}

bool Game::isGameOver() const {
    return board.isCheckmate(Color::RED) || board.isCheckmate(Color::BLACK);
}

Color Game::getWinner() const {
    if (board.isCheckmate(Color::RED)) return Color::BLACK;
    if (board.isCheckmate(Color::BLACK)) return Color::RED;
    return Color::NONE;
}

int Game::moveCount() const {
    return static_cast<int>(history.size());
}

bool Game::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;
    out << board.toFEN() << "\n";
    out << (currentTurn == Color::RED ? "r" : "b") << "\n";
    out << history.size() << "\n";
    for (const auto& m : history) {
        out << m.from.row << " " << m.from.col << " "
            << m.to.row << " " << m.to.col << " "
            << (m.hasCaptured ? "1" : "0") << "\n";
    }
    return true;
}

bool Game::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    std::string fen, turnStr;
    std::getline(in, fen);
    std::getline(in, turnStr);

    Board newBoard;
    if (!newBoard.fromFEN(fen)) return false;

    size_t histSize;
    in >> histSize;

    std::vector<Move> newHistory;
    for (size_t i = 0; i < histSize; ++i) {
        int fr, fc, tr, tc, hasCap;
        in >> fr >> fc >> tr >> tc >> hasCap;
        Move m({fr, fc}, {tr, tc}, Piece());
        m.hasCaptured = (hasCap != 0);
        newHistory.push_back(m);
    }

    board = newBoard;
    currentTurn = (turnStr == "r") ? Color::RED : Color::BLACK;
    history = std::move(newHistory);
    return true;
}
