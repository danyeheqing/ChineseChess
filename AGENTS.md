# 中国象棋 — Agent 快速参考

## 构建

```bash
cmake -S . -B build && cmake --build build
./build/ChineseChess
```

- C++17, CMake ≥ 3.10
- 静态链接：`cmake -S . -B build -DSTATIC_LINK=ON && cmake --build build`
- MinGW 交叉编译 Windows exe：`-DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-mingw64.cmake -DSTATIC_LINK=ON`
- 构建产物目录 `build/`, `build-linux/`, `build-win/` 已在 `.gitignore`

## 目录结构

```
include/        # .h 头文件
  core/         # Board, Piece, Move, Game
  ui/           # Renderer, Input
  utils/Types.h # PieceType, Color, Position 枚举/结构
src/
  core/         # .cpp 实现
  ui/
  main.cpp      # 入口：菜单循环 + handleGame 游戏循环
```

## 核心架构

- `Game` 持有 `Board board`, `Color currentTurn`, `vector<Move> history`
- `Board` 用 `Piece squares[10][9]` 存盘面，`isValidMove()` / `isValidMoveReason()` 校验走法
- `Input::parse()` 返回 `InputResult { MOVE / CANDIDATE / SAVE / UNDO / HELP / QUIT / INVALID }`
- `Renderer::draw()` 负责所有控制台输出，独立于游戏逻辑

## 渲染约定

| 规则 | 值 |
|---|---|
| 红方 ANSI | `\033[31m` |
| 橙方（原黑方）ANSI | `\033[33m` |
| 重置 | `\033[0m` |
| 棋子格式 | `(帅)` — 括号 1 + 汉字 2 + 反括号 1 = 4 列，对齐格线 `────` |
| 显示用 | `Piece::chineseSymbol()` |
| FEN 序列化用 | `Piece::symbol()`（大小写字母） |
| 棋盘宽 | 48 列（TOP/MID/BOT_LINE 常量） |
| 黑方在 UI 中称"橙方" | `Renderer::draw()` 和 `Input::prompt()` 均用"橙方" |

## 输入格式

| 输入 | 含义 |
|---|---|
| `9484` | 从 (9,4) 走到 (8,4) |
| `94` | 查询 (9,4) 候选走法 |
| `94 84` | 同上，空格分隔紧凑格式 |
| `9 4 8 4` | 空格分隔完整格式 |
| `s` / `save` / `s <name>` / `save <name>` | 保存 |
| `u` / `h` / `q` | 悔棋 / 帮助 / 返回主菜单 |

- 空输入忽略，EOF 检测通过 `std::getline` 返回值
- 报错用中文，给出具体原因（马脚被蹩住、炮需要隔子吃 等）
- 非棋盘变动操作后 `"按回车继续..."` → `system("clear")` → 重绘

## 坐标系统

- 10 行 × 9 列，红方在下（行 5-9），黑方在上（行 0-4）
- 红方九宫：行 7-9, 列 3-5；黑方九宫：行 0-2, 列 3-5
- `PieceType` 枚举顺序：KING(0), ADVISOR(1), BISHOP(2), KNIGHT(3), ROOK(4), CANNON(5), PAWN(6) — `chineseSymbol()` 依赖此顺序

## 保存 / 读取

- 保存至 `save/<文件名>.save`
- 文件名禁止 `/` `\` `\0` `:` `*` `?` `"` `<` `>` `|` 及 `..`
- 读取时列出 `save/*.save` 支持编号选择或输入完整路径
- 存档格式：FEN 棋盘 + 回合色 + 历史步数 + 历史走法列表

## 关键方法

- `Board::isValidMoveReason(from, to, color)` — 返回空字符串表示合法，否则返回中文错误原因
- `Board::isValidMove(from, to, color)` — 返回 bool，包含将军/将帅对面检测
- `Board::isKingFace()` — 将帅对面检测
- `Board::isCheckmate(color)` — 穷举所有走法
