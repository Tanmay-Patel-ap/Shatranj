# Shatranj — C++ Chess Engine

**Shatranj** is a modern C++17 Chess Engine and desktop application built with a decoupled OOP core and an SFML 3.x graphical interface.

## Current Status (`v0.5.0`)

- Polymorphic OOP `Piece` hierarchy (`Pawn`, `Knight`, `Bishop`, `Rook`, `Queen`, `King`) with `Move` and `Color`
- `Board` 8×8 `std::shared_ptr<Piece>` state with reversible `makeMove()` / `unmakeMove()` via `UndoState`
- Full FIDE rules: legal move filtering, reverse-perspective `isSquareAttacked()` / `isInCheck()`, castling, en passant, pawn promotion (`Q/R/B/N`), checkmate, stalemate, and insufficient material
- `ChessClock` steady-clock timer with presets (`1`, `3`, `5`, `10` min, `Infinite`), custom per-player White/Black base times + increment, `MM:SS` / `Inf` formatting, and auto-flagging
- `Game` state coordinator decoupled from SFML (`Offer Draw`, `Resign`, `Hint`, configurable `Undo` & `Hints`)
- `Renderer` SFML 3.x GUI with mode selection (`2 Players` / `vs Bot` with side & difficulty), pre-match rules (`Undo`, `Hints` Low/Med/High), time-control setup screen, 8×8 board, piece sprite cache, legal move/check/last-move/hint highlights, promotion picker, digital clock HUD, live evaluation bar + material advantage (`+1/+3/+5/+9`), and `Hint (H)` / `Undo (U)` / `Offer Draw` / `Resign` controls
- `Bot` Minimax + Alpha-Beta search engine (`depth 2–5`) and static evaluator using standard material weights (`P=100, N=300, B=300, R=500, Q=900`) and 8×8 Piece-Square Tables (PSTs)

## Prerequisites

- **C++17 compiler** (tested with MSYS2 UCRT64 `g++` 15.2.0)
- **CMake** (>= 3.16)
- **SFML 3.x** (`Graphics`, `Window`, `System`; tested with SFML 3.0.2)

## Build & Run

`build.bat` and `run.bat` verify all toolchain and asset entries in `requirements.txt` automatically before building or launching.

### Quick Start (Windows)

```powershell
.\build.bat        # Configure & build (pass "clean" for a fresh rebuild)
.\run.bat          # Launch Shatranj (auto-builds if missing)
```

### Manual CMake

```bash
cmake -B build
cmake --build build
./build/Shatranj
```
