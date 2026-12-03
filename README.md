# Shatranj — C++ Chess Engine

**Shatranj** is a modern C++17 Chess Engine built with a clean OOP architecture.

## Current Status (`v0.2.0`)

- Polymorphic OOP `Piece` hierarchy (`Pawn`, `Knight`, `Bishop`, `Rook`, `Queen`, `King`) with `Move` and `Color`
- `Board` 8×8 `std::shared_ptr<Piece>` state with starting setup and ASCII `printBoard()`
- Reversible `makeMove()` / `unmakeMove()` via `UndoState` (restoring captures and `hasMoved` flags)
- Reverse-perspective `isSquareAttacked()` and `isInCheck()` detection
- Strict `getLegalMoves()` and `getLegalMovesFrom()` filtering verified with pin, checkmate, and Perft tests

## Prerequisites

- **C++17 compiler** (tested with MSYS2 UCRT64 `g++` 15.2.0)
- **CMake** (>= 3.16)

## Build & Run

### Quick Start (Windows)

```powershell
.\build.bat        # Configure & build (pass "clean" for a fresh rebuild)
.\run.bat          # Run build\Shatranj.exe (auto-builds if missing)
```

### Manual CMake

```bash
cmake -B build
cmake --build build
./build/Shatranj
```
