# C++ Chess Engine

A console chess game written in C++17. Play against another person or against a CPU opponent, with optional chess clocks and full rules support.

## Features

- **Two modes:** Human vs Human, or Human vs CPU (the CPU can play White or Black)
- **AI opponent:** minimax search with alpha-beta pruning and four difficulty levels (search depth 1, 3, 4, 5)
- **Complete piece movement:** pawn, knight, bishop, rook, queen, king
- **Special moves:** castling (both sides), en passant, pawn promotion
- **Game-ending rules:** check, checkmate, stalemate, threefold repetition, 50-move rule, insufficient material
- **Optional chess clock:** Bullet (1 min), Blitz (5 min), Rapid (10 min), Classical (30 min), or a custom time per side. A player who runs out of time loses
- **Move history:** printed in algebraic notation (`e4`, `Nf3`, `Bxc6`, `O-O`, `e8=Q`, with `+` for check and `#` for checkmate)
- **Input validation:** invalid squares, empty squares, and the wrong player's pieces are rejected with a clear message
- **Undo support:** every move can be fully reversed, which the AI uses during search

## How to build and run

Requires a C++17 compiler such as `g++` (MSYS2/MinGW on Windows).

```bash
g++ -std=c++17 main.cpp Game.cpp Board.cpp Pieces.cpp AI.cpp -o chess
./chess        # on Windows PowerShell: .\chess
```

## How to play

Choose a mode and optional timer at startup. Each turn you are asked for two squares:

```
Enter piece to move (e.g. e2), or 'quit': e2
Enter destination (e.g. e4): e4
```

Uppercase letters are White, lowercase are Black, and `.` is an empty square:

```
8 r n b q k b n r
7 p p p p p p p p
6 . . . . . . . .
5 . . . . . . . .
4 . . . . . . . .
3 . . . . . . . .
2 P P P P P P P P
1 R N B Q K B N R
  a b c d e f g h
```

To castle, move the king two squares (for example `e1` then `g1`). The rook moves automatically. When a pawn reaches the last rank, you are asked which piece to promote to (Q, R, B, N).

## How it works

| File | Purpose |
| --- | --- |
| `Types.h` | `Color`, `Move`, and `MoveRecord` (everything needed to undo a move) |
| `Piece.h` | Abstract `Piece` base class with a virtual `getLegalMoves` |
| `Pieces.h` / `Pieces.cpp` | `Pawn`, `Bishop`, `Knight`, `Rook`, `Queen`, `King` |
| `Board.h` / `Board.cpp` | 8x8 grid of `unique_ptr<Piece>` with get, set, release, and print |
| `Game.h` / `Game.cpp` | Rules, turn handling, check detection, draws, history, timer |
| `AI.h` / `AI.cpp` | Minimax with alpha-beta pruning and material evaluation |
| `main.cpp` | Setup menus and the game loop |

### Design notes

- **Move generation** is two steps. Each piece returns its pseudo-legal moves, then `Game::filterLegalMoves` simulates each move and discards any that leave the mover's own king in check.
- **Checkmate and stalemate** both come from "no legal moves", split by whether the side to move is in check.
- **Threefold repetition** uses a position key built from piece placement, side to move, castling rights, and en passant availability.
- **Undo** relies on `MoveRecord`, which stores captured pieces, en passant details, promotion, castling, the 50-move clock, and the previous last move.
- **AI search** calls `movePiece` with a `simulate` flag that skips printing, notation, and game-state checks, then `undoMove` to restore the board.
- **Evaluation** counts material only: pawn 100, knight 300, bishop 300, rook 500, queen 900.

## Development history

1. Defined the `Piece` hierarchy and the board, then implemented move logic for all six pieces.
2. Added check detection and legal move filtering, then castling.
3. Added en passant, pawn promotion, and a `MoveRecord`-based `undoMove`.
4. Added checkmate, stalemate, threefold repetition, the 50-move rule, and insufficient material.
5. Built the minimax AI with alpha-beta pruning, then difficulty levels.
6. Added input validation, algebraic move history, and the optional chess clock.
7. Refactored the single file into headers and sources.

## First successful build

After the refactor, the first build failed with a long list of errors. Nearly all of them traced back to two mistakes: `Piece.h` still used an unqualified `vector` without including `<vector>`, and `Piece`'s code had been pasted into `Pieces.h` instead. Fixing those two files cleared the list. The project then compiled with `g++ -std=c++17`, the board printed correctly, and moves, CPU play, and castling worked in manual testing.

## Future optimizations

This is a working first version, with improvements still planned:

- **Memory:** captured pieces and replaced pawns held in `MoveRecord` are never deleted in real games, which leaks memory. Switching to smart pointers or explicit cleanup would fix it.
- **AI speed:** search is slow at higher depths because `isInCheck` regenerates moves repeatedly. Planned fixes are move ordering (captures first), quiescence search, and caching king positions.
- **AI strength:** evaluation is material only. Piece-square tables, king safety, and an opening book would make it play better.
- **Timer:** the clock is only checked after a move is entered, not live.
- **Notation:** no disambiguation when two identical pieces can reach the same square.
- **Features:** resign and draw offers, undo for human players, and save/load from move history.
- **Testing:** unit tests for tricky rules, using perft counts to verify move generation.
- **Known issues:** several small bugs were noticed during play-testing and are still to be addressed.
