#include "ui/Input.h"
#include <sstream>
#include <algorithm>

InputResult Input::parse(const std::string& line) {
    InputResult result;
    std::string trimmed = line;
    trimmed.erase(0, trimmed.find_first_not_of(" \t"));
    trimmed.erase(trimmed.find_last_not_of(" \t") + 1);

    if (trimmed.empty()) {
        result.type = InputResult::INVALID;
        result.errorMsg = "输入为空";
        return result;
    }

    char cmd = trimmed[0];
    if (cmd == 'q' || cmd == 'Q') {
        result.type = InputResult::QUIT;
        return result;
    }
    if (cmd == 'h' || cmd == 'H') {
        result.type = InputResult::HELP;
        return result;
    }
    if (cmd == 'u' || cmd == 'U') {
        result.type = InputResult::UNDO;
        return result;
    }

    if (trimmed == "save" || trimmed == "SAVE" ||
        trimmed == "s" || trimmed == "S") {
        result.type = InputResult::SAVE;
        result.filename = "";
        return result;
    }
    if (trimmed.size() > 5 &&
        (trimmed.substr(0, 4) == "save" || trimmed.substr(0, 4) == "SAVE") &&
        trimmed[4] == ' ') {
        result.type = InputResult::SAVE;
        result.filename = trimmed.substr(5);
        return result;
    }
    if (trimmed.size() > 1 && (trimmed[0] == 's' || trimmed[0] == 'S') && trimmed[1] == ' ') {
        result.type = InputResult::SAVE;
        result.filename = trimmed.substr(2);
        return result;
    }

    if (trimmed.size() > 5 && (trimmed.substr(0, 4) == "load" || trimmed.substr(0, 4) == "LOAD") && trimmed[4] == ' ') {
        result.type = InputResult::LOAD;
        result.filename = trimmed.substr(5);
        if (result.filename.empty()) {
            result.type = InputResult::INVALID;
            result.errorMsg = "缺少文件名，用法：load <文件名>";
        }
        return result;
    }

    std::istringstream iss(trimmed);
    int a, b, c, d;

    // Compact "r1c1 r2c2" (e.g. "94 84")
    if (trimmed.size() == 5 && trimmed[2] == ' ' &&
        trimmed[0] >= '0' && trimmed[0] <= '9' &&
        trimmed[1] >= '0' && trimmed[1] <= '9' &&
        trimmed[3] >= '0' && trimmed[3] <= '9' &&
        trimmed[4] >= '0' && trimmed[4] <= '9') {
        result.type = InputResult::MOVE;
        result.from = {trimmed[0] - '0', trimmed[1] - '0'};
        result.to   = {trimmed[3] - '0', trimmed[4] - '0'};
        return result;
    }

    // Compact "r1c1r2c2" (e.g. "9484")
    if (trimmed.size() == 4 &&
        trimmed.find_first_not_of("0123456789") == std::string::npos) {
        result.type = InputResult::MOVE;
        result.from = {trimmed[0] - '0', trimmed[1] - '0'};
        result.to   = {trimmed[2] - '0', trimmed[3] - '0'};
        return result;
    }

    // Compact "rc" (e.g. "94")
    if (trimmed.size() == 2 &&
        trimmed.find_first_not_of("0123456789") == std::string::npos) {
        result.type = InputResult::CANDIDATE;
        result.from = {trimmed[0] - '0', trimmed[1] - '0'};
        return result;
    }

    if (iss >> a >> b >> c >> d) {
        result.type = InputResult::MOVE;
        result.from = {a, b};
        result.to = {c, d};
        return result;
    }

    iss.clear();
    iss.str(trimmed);
    if (iss >> a >> b && iss.eof()) {
        result.type = InputResult::CANDIDATE;
        result.from = {a, b};
        return result;
    }

    result.type = InputResult::INVALID;
    result.errorMsg = "输入有误，输入 h 查看帮助";
    return result;
}

std::string Input::prompt(Color currentTurn) {
    if (currentTurn == Color::RED)
        return "\033[31m红方\033[0m> ";
    else
        return "\033[33m橙方\033[0m> ";
}
