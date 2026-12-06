#include "ChessClock.h"
#include <cstdio>

ChessClock::ChessClock()
    : whiteTime(0),
      blackTime(0),
      increment(0),
      whiteInfinite(false),
      blackInfinite(false),
      running(false) {}

void ChessClock::init(int whiteMinutes, int blackMinutes, int incSeconds) {
    whiteInfinite = (whiteMinutes <= 0);
    blackInfinite = (blackMinutes <= 0);
    whiteTime = std::chrono::milliseconds(whiteInfinite ? 0 : static_cast<long long>(whiteMinutes) * 60000);
    blackTime = std::chrono::milliseconds(blackInfinite ? 0 : static_cast<long long>(blackMinutes) * 60000);
    increment = std::chrono::milliseconds(incSeconds > 0 ? static_cast<long long>(incSeconds) * 1000 : 0);
    running = false;
}

void ChessClock::start() {
    lastTick = std::chrono::steady_clock::now();
    running = true;
}

void ChessClock::stop() {
    running = false;
}

void ChessClock::update(Color activeTurn) {
    if (!running) {
        return;
    }
    const auto now = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTick);
    lastTick = now;

    if (activeTurn == Color::White) {
        if (!whiteInfinite) {
            whiteTime = (elapsed >= whiteTime) ? std::chrono::milliseconds(0) : (whiteTime - elapsed);
        }
    } else if (!blackInfinite) {
        blackTime = (elapsed >= blackTime) ? std::chrono::milliseconds(0) : (blackTime - elapsed);
    }
}

void ChessClock::switchTurn(Color completedTurn) {
    if (completedTurn == Color::White) {
        if (!whiteInfinite) {
            whiteTime += increment;
        }
    } else if (!blackInfinite) {
        blackTime += increment;
    }
    lastTick = std::chrono::steady_clock::now();
}

bool ChessClock::isFlagged(Color color) const {
    if (color == Color::White) {
        return !whiteInfinite && whiteTime.count() <= 0;
    }
    return !blackInfinite && blackTime.count() <= 0;
}

std::string ChessClock::getFormattedTime(Color color) const {
    const bool isInf = (color == Color::White) ? whiteInfinite : blackInfinite;
    if (isInf) {
        return "Inf";
    }
    const long long ms = (color == Color::White) ? whiteTime.count() : blackTime.count();
    const int totalSec = static_cast<int>(ms / 1000);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d", totalSec / 60, totalSec % 60);
    return std::string(buf);
}
