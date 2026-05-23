#pragma once

#include "utils/Types.h"
#include <string>

struct InputResult {
    enum Type { MOVE, CANDIDATE, SAVE, LOAD, UNDO, HELP, QUIT, INVALID };
    Type type;
    Position from;
    Position to;
    std::string filename;
    std::string errorMsg;
};

class Input {
public:
    InputResult parse(const std::string& line);
    std::string prompt(Color currentTurn);
};
