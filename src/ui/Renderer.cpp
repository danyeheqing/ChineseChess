#include "ui/Renderer.h"
#include "core/Board.h"
#include "core/Game.h"
#include <iostream>
#include <cstdlib>

#define RED_COLOR   "\033[31m"
#define ORANGE_COLOR "\033[33m"
#define RESET_COLOR  "\033[0m"

static const char* TOP_LINE     = "  ┌────┬────┬────┬────┬────┬────┬────┬────┬────┐";
static const char* MID_LINE     = "  ├────┼────┼────┼────┼────┼────┼────┼────┼────┤";
static const char* BOT_LINE     = "  └────┴────┴────┴────┴────┴────┴────┴────┴────┘";
static const char* RIVER_TOP    = "  ├────┴────┴────┴────┴────┴────┴────┴────┴────┤";
static const char* RIVER_BOTTOM = "  ├────┬────┬────┬────┬────┬────┬────┬────┬────┤";
static const char* RIVER_TEXT   = "  │        楚  河               漠  界         │";
static const char* COL_HEADER   = "    0    1    2    3    4    5    6    7    8";

void Renderer::drawMenu() {
    system("clear");
    std::cout << "╔══════════════════════════════╗\n";
    std::cout << "║       中  国  象  棋         ║\n";
    std::cout << "╠══════════════════════════════╣\n";
    std::cout << "║  请选择功能（输入 1-4）      ║\n";
    std::cout << "║  1. 新游戏                   ║\n";
    std::cout << "║  2. 读取对局                 ║\n";
    std::cout << "║  3. 操作说明                 ║\n";
    std::cout << "║  4. 退出                     ║\n";
    std::cout << "╚══════════════════════════════╝\n";
    std::cout << "> ";
}

void Renderer::draw(const Board& board, Color currentTurn, bool inCheck, int moveCount) {
    system("clear");

    int round = moveCount / 2 + 1;
    const char* side = (currentTurn == Color::RED) ? "红方" : "橙方";

    std::cout << "  【中国象棋】" << "\n";
    const char* turnColor = (currentTurn == Color::RED) ? RED_COLOR : ORANGE_COLOR;
    std::cout << "  第 " << round << " 回合  " << turnColor << side << RESET_COLOR << " 回合";
    if (inCheck) std::cout << "  将军！";
    std::cout << "\n\n";

    std::cout << COL_HEADER << "\n";
    std::cout << TOP_LINE << "\n";

    for (int r = 0; r < ROWS; ++r) {
        std::cout << ' ' << r;
        for (int c = 0; c < COLS; ++c) {
            const Piece& p = *board.at(r, c);
            std::cout << "│";
            if (!p.alive || p.color == Color::NONE) {
                std::cout << "    ";
            } else {
                const char* colorCode = (p.color == Color::RED) ? RED_COLOR : ORANGE_COLOR;
                std::cout << "(" << colorCode << p.chineseSymbol() << RESET_COLOR << ")";
            }
        }
        std::cout << "│\n";

        if (r == 4) {
            std::cout << RIVER_TOP << "\n";
            std::cout << RIVER_TEXT << "\n";
            std::cout << RIVER_BOTTOM << "\n";
        } else if (r < 9) {
            std::cout << MID_LINE << "\n";
        } else {
            std::cout << BOT_LINE << "\n";
        }
    }

    std::cout << COL_HEADER << "\n\n";
}

void Renderer::drawCandidateMoves(const Board& board, Position from, Color currentTurn) {
    const Piece& p = *board.at(from.row, from.col);
    if (!p.alive || p.color != currentTurn) {
        showMessage("该位置没有己方棋子");
        return;
    }

    std::string name = "(" + p.chineseSymbol() + ")";
    showMessage(name + " 在 (" + std::to_string(from.row) + "," + std::to_string(from.col) + ") 可以走的走法：");

    bool found = false;
    for (int tr = 0; tr < ROWS; ++tr) {
        for (int tc = 0; tc < COLS; ++tc) {
            if (board.isValidMove(from, {tr, tc}, currentTurn)) {
                const Piece& target = *board.at(tr, tc);
                std::cout << "  -> (" << tr << "," << tc << ")";
                if (target.alive) {
                    std::cout << "  吃 (" << target.chineseSymbol() << ")";
                }
                std::cout << "\n";
                found = true;
            }
        }
    }
    if (!found) showMessage("  无合法走法");
}

void Renderer::drawGameOver(Color winner) {
    if (winner == Color::NONE) return;
    const char* w = (winner == Color::RED) ? "红方" : "橙方";
    std::cout << "╔══════════════════════╗\n";
    std::cout << "║      游 戏 结 束      ║\n";
    std::cout << "║    " << w << " 获胜！      ║\n";
    std::cout << "╚══════════════════════╝\n";
}

void Renderer::showMessage(const std::string& msg) {
    std::cout << ">> " << msg << "\n";
}

void Renderer::showHelp() {
    std::cout << "\n操作说明：\n";
    std::cout << "  走棋：输入起点和终点坐标，如 9 4 8 4 或 9484\n";
    std::cout << "  查询：输入一个坐标查看该位置棋子的候选走法\n";
    std::cout << "  save <文件名>  保存对局\n";
    std::cout << "  u              悔棋\n";
    std::cout << "  h              显示帮助\n";
    std::cout << "  q              返回主菜单\n";
    std::cout << "示例：9484  将 (9,4) 的帅向前走一步到 (8,4)\n";
    std::cout << "      94 84  同上，加空格也支持\n\n";
}
