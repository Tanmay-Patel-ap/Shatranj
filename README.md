# Shatranj — C++ Chess Engine

**Shatranj** is a modern C++17 Chess Engine built with a clean OOP architecture.

## Current Status

- **Milestone 0.1 (`v0.1.0`) — Complete & Verified**
  - `Move` coordinate struct and `Color` enum
  - Abstract polymorphic `Piece` base class (`getSymbol()`, `getPseudoLegalMoves()`) with `Pawn`, `Knight`, `Bishop`, `Rook`, `Queen`, and `King`
  - `Board` 8×8 `std::shared_ptr<Piece>` representation with standard starting setup and `printBoard()`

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
