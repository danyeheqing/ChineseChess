#include "core/Board.h"
#include <cstdlib>
#include <cctype>

Board::Board() {
    init();
}

void Board::clear() {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            squares[r][c] = Piece();
}

void Board::init() {
    clear();

    auto set = [&](int r, int c, PieceType t, Color col) {
        squares[r][c] = Piece(t, col);
    };

    // Black pieces (top, rows 0-4)
    set(0, 0, PieceType::ROOK, Color::BLACK);
    set(0, 1, PieceType::KNIGHT, Color::BLACK);
    set(0, 2, PieceType::BISHOP, Color::BLACK);
    set(0, 3, PieceType::ADVISOR, Color::BLACK);
    set(0, 4, PieceType::KING, Color::BLACK);
    set(0, 5, PieceType::ADVISOR, Color::BLACK);
    set(0, 6, PieceType::BISHOP, Color::BLACK);
    set(0, 7, PieceType::KNIGHT, Color::BLACK);
    set(0, 8, PieceType::ROOK, Color::BLACK);
    set(2, 1, PieceType::CANNON, Color::BLACK);
    set(2, 7, PieceType::CANNON, Color::BLACK);
    set(3, 0, PieceType::PAWN, Color::BLACK);
    set(3, 2, PieceType::PAWN, Color::BLACK);
    set(3, 4, PieceType::PAWN, Color::BLACK);
    set(3, 6, PieceType::PAWN, Color::BLACK);
    set(3, 8, PieceType::PAWN, Color::BLACK);

    // Red pieces (bottom, rows 5-9)
    set(9, 0, PieceType::ROOK, Color::RED);
    set(9, 1, PieceType::KNIGHT, Color::RED);
    set(9, 2, PieceType::BISHOP, Color::RED);
    set(9, 3, PieceType::ADVISOR, Color::RED);
    set(9, 4, PieceType::KING, Color::RED);
    set(9, 5, PieceType::ADVISOR, Color::RED);
    set(9, 6, PieceType::BISHOP, Color::RED);
    set(9, 7, PieceType::KNIGHT, Color::RED);
    set(9, 8, PieceType::ROOK, Color::RED);
    set(7, 1, PieceType::CANNON, Color::RED);
    set(7, 7, PieceType::CANNON, Color::RED);
    set(6, 0, PieceType::PAWN, Color::RED);
    set(6, 2, PieceType::PAWN, Color::RED);
    set(6, 4, PieceType::PAWN, Color::RED);
    set(6, 6, PieceType::PAWN, Color::RED);
    set(6, 8, PieceType::PAWN, Color::RED);
}

Piece* Board::at(int row, int col) {
    if (!inBounds(row, col)) return nullptr;
    return &squares[row][col];
}

const Piece* Board::at(int row, int col) const {
    if (!inBounds(row, col)) return nullptr;
    return &squares[row][col];
}

bool Board::inBounds(int row, int col) const {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

bool Board::inPalace(int row, int col, Color color) const {
    if (col < 3 || col > 5) return false;
    if (color == Color::RED) return row >= 7 && row <= 9;
    return row >= 0 && row <= 2;
}

bool Board::inOwnHalf(int row, int col, Color color) const {
    if (color == Color::RED) return row >= 5 && row <= 9;
    return row >= 0 && row <= 4;
}

Position Board::findKing(Color color) const {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            if (squares[r][c].type == PieceType::KING && squares[r][c].color == color && squares[r][c].alive)
                return {r, c};
    return {-1, -1};
}

bool Board::isKingFace() const {
    Position rk = findKing(Color::RED);
    Position bk = findKing(Color::BLACK);
    if (rk.col != bk.col) return false;
    int minR = std::min(rk.row, bk.row);
    int maxR = std::max(rk.row, bk.row);
    for (int r = minR + 1; r < maxR; ++r)
        if (squares[r][rk.col].alive) return false;
    return true;
}

bool Board::isInCheck(Color color) const {
    Position kingPos = findKing(color);
    if (kingPos.row == -1) return true;
    Color enemy = (color == Color::RED) ? Color::BLACK : Color::RED;

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            const Piece& p = squares[r][c];
            if (!p.alive || p.color != enemy) continue;
            if (isValidMove({r, c}, kingPos, enemy)) return true;
        }
    }
    return false;
}

bool Board::isCheckmate(Color color) const {
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            const Piece& p = squares[r][c];
            if (!p.alive || p.color != color) continue;
            for (int tr = 0; tr < ROWS; ++tr) {
                for (int tc = 0; tc < COLS; ++tc) {
                    if (!isValidMove({r, c}, {tr, tc}, color)) continue;
                    Board copy = *this;
                    copy.squares[tr][tc] = copy.squares[r][c];
                    copy.squares[r][c] = Piece();
                    if (!copy.isInCheck(color)) return false;
                }
            }
        }
    }
    return true;
}

bool Board::isValidMove(Position from, Position to, Color currentTurn) const {
    if (!inBounds(from.row, from.col) || !inBounds(to.row, to.col)) return false;
    const Piece& piece = squares[from.row][from.col];
    if (!piece.alive || piece.color != currentTurn) return false;
    if (from == to) return false;
    const Piece& target = squares[to.row][to.col];
    if (target.alive && target.color == currentTurn) return false;

    bool valid = false;
    switch (piece.type) {
        case PieceType::KING:    valid = canMoveKing(from, to); break;
        case PieceType::ADVISOR: valid = canMoveAdvisor(from, to); break;
        case PieceType::BISHOP:  valid = canMoveBishop(from, to); break;
        case PieceType::KNIGHT:  valid = canMoveKnight(from, to); break;
        case PieceType::ROOK:    valid = canMoveRook(from, to); break;
        case PieceType::CANNON:  valid = canMoveCannon(from, to); break;
        case PieceType::PAWN:    valid = canMovePawn(from, to); break;
        default: return false;
    }
    if (!valid) return false;

    // Check if move would leave own king in check or cause king face
    Board copy = *this;
    copy.squares[to.row][to.col] = copy.squares[from.row][from.col];
    copy.squares[from.row][from.col] = Piece();
    if (copy.isKingFace()) return false;
    if (copy.isInCheck(currentTurn)) return false;
    return true;
}

std::string Board::isValidMoveReason(Position from, Position to, Color currentTurn) const {
    if (!inBounds(from.row, from.col) || !inBounds(to.row, to.col))
        return "目标位置超出棋盘范围";

    const Piece& piece = squares[from.row][from.col];
    if (!piece.alive)
        return "该位置没有棋子";
    if (piece.color != currentTurn)
        return "该棋子不属于己方";

    if (from == to)
        return "起点和终点相同";

    const Piece& target = squares[to.row][to.col];
    if (target.alive && target.color == currentTurn)
        return "目标位置有己方棋子";

    Color c = piece.color;
    bool valid = false;
    switch (piece.type) {
        case PieceType::KING:
            if (!inPalace(to.row, to.col, c))
                return "将/帅不能离开九宫";
            valid = canMoveKing(from, to);
            if (!valid) return "将/帅只能走一步";
            break;

        case PieceType::ADVISOR:
            if (!inPalace(to.row, to.col, c))
                return "仕/士不能离开九宫";
            valid = canMoveAdvisor(from, to);
            if (!valid) return "仕/士只能斜走一步";
            break;

        case PieceType::BISHOP:
            if (!inOwnHalf(to.row, to.col, c))
                return "相/象不能过河";
            valid = canMoveBishop(from, to);
            if (!valid) {
                int dr = abs(from.row - to.row);
                int dc = abs(from.col - to.col);
                if (dr == 2 && dc == 2) {
                    int br = (from.row + to.row) / 2;
                    int bc = (from.col + to.col) / 2;
                    if (squares[br][bc].alive)
                        return "相/象眼被堵住";
                }
                return "相/象只能走田字";
            }
            break;

        case PieceType::KNIGHT:
            valid = canMoveKnight(from, to);
            if (!valid) {
                int dr = to.row - from.row;
                int dc = to.col - from.col;
                if (abs(dr) == 2 && abs(dc) == 1) {
                    int br = from.row + (dr > 0 ? 1 : -1);
                    if (squares[br][from.col].alive)
                        return "马脚被蹩住";
                } else if (abs(dr) == 1 && abs(dc) == 2) {
                    int bc = from.col + (dc > 0 ? 1 : -1);
                    if (squares[from.row][bc].alive)
                        return "马脚被蹩住";
                }
                return "马不能这样走";
            }
            break;

        case PieceType::ROOK:
            if (from.row != to.row && from.col != to.col)
                return "車只能走直线";
            valid = canMoveRook(from, to);
            if (!valid) return "棋子被阻挡，无法移动";
            break;

        case PieceType::CANNON:
            if (from.row != to.row && from.col != to.col)
                return "炮只能走直线";
            valid = canMoveCannon(from, to);
            if (!valid) {
                if (!target.alive)
                    return "炮不能越子移动";
                else
                    return "炮需要隔一个子才能吃";
            }
            break;

        case PieceType::PAWN:
            valid = canMovePawn(from, to);
            if (!valid) {
                int dc = abs(from.col - to.col);
                bool crossed = !inOwnHalf(from.row, from.col, c);
                if (!crossed && dc != 0)
                    return "兵/卒过河前只能直走";
                return "兵/卒不能这样走";
            }
            break;

        default:
            return "无效的棋子类型";
    }
    if (!valid) return "该棋子不能这样走";

    Board copy = *this;
    copy.squares[to.row][to.col] = copy.squares[from.row][from.col];
    copy.squares[from.row][from.col] = Piece();
    if (copy.isKingFace())
        return "走棋后会导致将帅对面";
    if (copy.isInCheck(currentTurn))
        return "走棋后会导致己方被将军";

    return "";
}

bool Board::canMoveKing(Position from, Position to) const {
    if (!inPalace(to.row, to.col, squares[from.row][from.col].color)) return false;
    int dr = abs(from.row - to.row);
    int dc = abs(from.col - to.col);
    return (dr + dc == 1);
}

bool Board::canMoveAdvisor(Position from, Position to) const {
    if (!inPalace(to.row, to.col, squares[from.row][from.col].color)) return false;
    int dr = abs(from.row - to.row);
    int dc = abs(from.col - to.col);
    return (dr == 1 && dc == 1);
}

bool Board::canMoveBishop(Position from, Position to) const {
    Color color = squares[from.row][from.col].color;
    if (!inOwnHalf(to.row, to.col, color)) return false;
    int dr = abs(from.row - to.row);
    int dc = abs(from.col - to.col);
    if (dr != 2 || dc != 2) return false;
    int blockR = (from.row + to.row) / 2;
    int blockC = (from.col + to.col) / 2;
    return !squares[blockR][blockC].alive;
}

bool Board::canMoveKnight(Position from, Position to) const {
    int dr = to.row - from.row;
    int dc = to.col - from.col;
    if (abs(dr) == 2 && abs(dc) == 1) {
        int blockR = from.row + (dr > 0 ? 1 : -1);
        return !squares[blockR][from.col].alive;
    }
    if (abs(dr) == 1 && abs(dc) == 2) {
        int blockC = from.col + (dc > 0 ? 1 : -1);
        return !squares[from.row][blockC].alive;
    }
    return false;
}

bool Board::canMoveRook(Position from, Position to) const {
    if (from.row != to.row && from.col != to.col) return false;
    if (from.row == to.row) {
        int minC = std::min(from.col, to.col);
        int maxC = std::max(from.col, to.col);
        for (int c = minC + 1; c < maxC; ++c)
            if (squares[from.row][c].alive) return false;
    } else {
        int minR = std::min(from.row, to.row);
        int maxR = std::max(from.row, to.row);
        for (int r = minR + 1; r < maxR; ++r)
            if (squares[r][from.col].alive) return false;
    }
    return true;
}

bool Board::canMoveCannon(Position from, Position to) const {
    if (from.row != to.row && from.col != to.col) return false;
    int count = 0;
    if (from.row == to.row) {
        int minC = std::min(from.col, to.col);
        int maxC = std::max(from.col, to.col);
        for (int c = minC + 1; c < maxC; ++c)
            if (squares[from.row][c].alive) ++count;
    } else {
        int minR = std::min(from.row, to.row);
        int maxR = std::max(from.row, to.row);
        for (int r = minR + 1; r < maxR; ++r)
            if (squares[r][from.col].alive) ++count;
    }
    const Piece& target = squares[to.row][to.col];
    if (!target.alive) return count == 0;
    return count == 1;
}

bool Board::canMovePawn(Position from, Position to) const {
    Color color = squares[from.row][from.col].color;
    int dr = to.row - from.row;
    int dc = to.col - from.col;
    int forward = (color == Color::RED) ? -1 : 1;
    bool crossed = !inOwnHalf(from.row, from.col, color);

    if (dc == 0 && dr == forward) return true;
    if (crossed && dr == 0 && abs(dc) == 1) return true;
    return false;
}

void Board::makeMove(const Move& move) {
    squares[move.to.row][move.to.col] = squares[move.from.row][move.from.col];
    squares[move.from.row][move.from.col] = Piece();
}

void Board::undoMove(const Move& move) {
    squares[move.from.row][move.from.col] = squares[move.to.row][move.to.col];
    if (move.hasCaptured)
        squares[move.to.row][move.to.col] = move.captured;
    else
        squares[move.to.row][move.to.col] = Piece();
}

std::string Board::toFEN() const {
    std::string fen;
    for (int r = 0; r < ROWS; ++r) {
        int empty = 0;
        for (int c = 0; c < COLS; ++c) {
            const Piece& p = squares[r][c];
            if (!p.alive) {
                ++empty;
                continue;
            }
            if (empty > 0) {
                fen += std::to_string(empty);
                empty = 0;
            }
            char sym = p.symbol();
            fen += sym;
        }
        if (empty > 0) fen += std::to_string(empty);
        if (r < ROWS - 1) fen += '/';
    }
    fen += " r - - 0 1";
    return fen;
}

static PieceType charToPieceType(char c) {
    switch (tolower(c)) {
        case 'k': return PieceType::KING;
        case 'a': return PieceType::ADVISOR;
        case 'b': return PieceType::BISHOP;
        case 'n': return PieceType::KNIGHT;
        case 'r': return PieceType::ROOK;
        case 'c': return PieceType::CANNON;
        case 'p': return PieceType::PAWN;
        default: return PieceType::NONE;
    }
}

bool Board::fromFEN(const std::string& fen) {
    clear();
    int r = 0, c = 0;
    for (char ch : fen) {
        if (ch == '/') {
            ++r;
            c = 0;
        } else if (ch >= '1' && ch <= '9') {
            c += (ch - '0');
        } else if (ch == ' ') {
            break;
        } else {
            if (r >= ROWS || c >= COLS) return false;
            PieceType type = charToPieceType(ch);
            if (type == PieceType::NONE) return false;
            Color color = isupper(ch) ? Color::RED : Color::BLACK;
            squares[r][c] = Piece(type, color);
            ++c;
        }
    }
    return true;
}
