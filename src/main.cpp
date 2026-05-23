#include "core/Game.h"
#include "ui/Renderer.h"
#include "ui/Input.h"
#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
#include <algorithm>

namespace fs = std::filesystem;

static bool isValidFilename(const std::string& name) {
    if (name.empty()) return false;
    for (char c : name) {
        if (c == '/' || c == '\\' || c == '\0' || c == ':' ||
            c == '*' || c == '?' || c == '"' || c == '<' ||
            c == '>' || c == '|') return false;
    }
    if (name.find("..") != std::string::npos) return false;
    return true;
}

static void handleGame(Game& game, Renderer& renderer, Input& input) {
    auto redraw = [&]() {
        renderer.draw(game.board, game.currentTurn,
                      game.board.isInCheck(game.currentTurn), game.moveCount());
    };
    auto waitForEnter = [&]() -> bool {
        std::cout << "\n按回车继续...";
        std::string dummy;
        return (bool)std::getline(std::cin, dummy);
    };

    std::string line;
    while (!game.isGameOver()) {
        std::cout << input.prompt(game.currentTurn);
        if (!std::getline(std::cin, line)) return;
        if (line.empty()) continue;

        InputResult result = input.parse(line);

        switch (result.type) {
            case InputResult::QUIT:
                return;

            case InputResult::HELP:
                renderer.showHelp();
                if (!waitForEnter()) return;
                redraw();
                continue;

            case InputResult::UNDO:
                game.undoLastMove();
                redraw();
                continue;

            case InputResult::CANDIDATE:
                renderer.drawCandidateMoves(game.board, result.from, game.currentTurn);
                if (!waitForEnter()) return;
                redraw();
                continue;

            case InputResult::INVALID:
                renderer.showMessage(result.errorMsg);
                if (!waitForEnter()) return;
                redraw();
                continue;

            case InputResult::MOVE: {
                std::string reason = game.board.isValidMoveReason(result.from, result.to, game.currentTurn);
                if (!reason.empty()) {
                    renderer.showMessage(reason);
                    if (!waitForEnter()) return;
                    redraw();
                    continue;
                }
                game.makeMove(result.from, result.to);
                redraw();
                break;
            }

            case InputResult::SAVE: {
                std::string filename = result.filename;
                if (filename.empty()) {
                    renderer.showMessage("输入文件名：");
                    if (!std::getline(std::cin, filename)) return;
                    if (filename.empty()) {
                        redraw();
                        continue;
                    }
                }
                if (!isValidFilename(filename)) {
                    renderer.showMessage("文件名包含非法字符，保存失败");
                    if (!waitForEnter()) return;
                    redraw();
                    continue;
                }
                fs::create_directories("save");
                std::string savePath = "save/" + filename + ".save";
                if (game.save(savePath))
                    renderer.showMessage("已保存到 " + savePath);
                else
                    renderer.showMessage("保存失败");
                if (!waitForEnter()) return;
                redraw();
                continue;
            }

            case InputResult::LOAD:
                renderer.showMessage("请回主菜单选择读取对局，输入 q 返回主菜单");
                if (!waitForEnter()) return;
                redraw();
                continue;

            default:
                continue;
        }
    }

    Color winner = game.getWinner();
    redraw();
    renderer.drawGameOver(winner);
    std::cout << "\n按回车返回主菜单...";
    std::getline(std::cin, line);
}

int main() {
    Renderer renderer;
    Input input;

    while (true) {
        renderer.drawMenu();

        std::string choice;
        if (!std::getline(std::cin, choice)) break;

        if (choice == "1") {
            Game game;
            renderer.showHelp();
            renderer.draw(game.board, game.currentTurn,
                          game.board.isInCheck(game.currentTurn), game.moveCount());
            handleGame(game, renderer, input);
        } else if (choice == "2") {
            std::vector<std::string> saveFiles;
            if (fs::exists("save") && fs::is_directory("save")) {
                for (auto& p : fs::directory_iterator("save")) {
                    if (p.path().extension() == ".save")
                        saveFiles.push_back(p.path().stem().string());
                }
            }

            if (saveFiles.empty()) {
                renderer.showMessage("save/ 目录下没有存档文件");
            } else {
                std::sort(saveFiles.begin(), saveFiles.end());
                renderer.showMessage("可用的存档：");
                for (size_t i = 0; i < saveFiles.size(); ++i)
                    std::cout << "  " << (i + 1) << ". " << saveFiles[i] << "\n";
            }
            renderer.showMessage("输入编号选择存档，或输入完整路径加载存档文件：");

            std::string loadInput;
            std::getline(std::cin, loadInput);

            std::string loadPath;
            bool isNumber = true;
            for (char c : loadInput) {
                if (c < '0' || c > '9') { isNumber = false; break; }
            }
            if (isNumber && !loadInput.empty()) {
                int idx = std::stoi(loadInput);
                if (idx >= 1 && idx <= (int)saveFiles.size()) {
                    loadPath = "save/" + saveFiles[idx - 1] + ".save";
                } else {
                    renderer.showMessage("编号超出范围");
                    std::cout << "\n按回车继续...";
                    std::getline(std::cin, loadInput);
                    continue;
                }
            } else {
                loadPath = loadInput;
            }

            Game game;
            if (game.load(loadPath)) {
                renderer.draw(game.board, game.currentTurn,
                              game.board.isInCheck(game.currentTurn), game.moveCount());
                handleGame(game, renderer, input);
            } else {
                renderer.showMessage("读取文件失败，按回车继续...");
                std::getline(std::cin, loadInput);
            }
        } else if (choice == "3") {
            renderer.showHelp();
            std::cout << "\n按回车返回主菜单...";
            std::getline(std::cin, choice);
        } else if (choice == "4") {
            break;
        } else {
            renderer.showMessage("输入有误，请选择 1-4。按回车继续...");
            std::getline(std::cin, choice);
        }
    }

    return 0;
}
