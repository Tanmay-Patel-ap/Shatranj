#include "ChessClock.h"
#include <cstdio>

ChessClock::ChessClock()
    : whiteTime(0), blackTime(0), increment(0), running(false) {}

void ChessClock::init(int whiteMinutes, int blackMinutes, int incSeconds) {
    initMs(static_cast<long long>(whiteMinutes) * 60 * 1000,
           static_cast<long long>(blackMinutes) * 60 * 1000,
           static_cast<long long>(incSeconds) * 1000);
}

void ChessClock::initMs(long long whiteMs, long long blackMs, long long incMs) {
    whiteTime = std::chrono::milliseconds(whiteMs > 0 ? whiteMs : 0);
    blackTime = std::chrono::milliseconds(blackMs > 0 ? blackMs : 0);
    increment = std::chrono::milliseconds(incMs > 0 ? incMs : 0);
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

    auto& target = (activeTurn == Color::White) ? whiteTime : blackTime;
    target = (elapsed >= target) ? std::chrono::milliseconds(0) : (target - elapsed);
}

void ChessClock::switchTurn(Color completedTurn) {
    if (completedTurn == Color::White) {
        whiteTime += increment;
    } else {
        blackTime += increment;
    }
    lastTick = std::chrono::steady_clock::now();
}

bool ChessClock::isFlagged(Color color) const {
    return getRemainingMs(color) <= 0;
}

long long ChessClock::getRemainingMs(Color color) const {
    return (color == Color::White) ? whiteTime.count() : blackTime.count();
}

std::string ChessClock::getFormattedTime(Color color) const {
    const long long ms = getRemainingMs(color);
    const int totalSec = static_cast<int>(ms / 1000);
    const int minutes = totalSec / 60;
    const int seconds = totalSec % 60;
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d", minutes, seconds);
    return std::string(buf);
}
