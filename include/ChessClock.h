#pragma once

#include "Piece.h"
#include <chrono>
#include <string>

class ChessClock {
private:
    std::chrono::milliseconds whiteTime;
    std::chrono::milliseconds blackTime;
    std::chrono::milliseconds increment;
    std::chrono::steady_clock::time_point lastTick;
    bool whiteInfinite;
    bool blackInfinite;
    bool running;

public:
    ChessClock();

    void init(int whiteMinutes, int blackMinutes, int incSeconds);
    void start();
    void stop();

    void update(Color activeTurn);
    void switchTurn(Color completedTurn);

    bool isFlagged(Color color) const;
    std::string getFormattedTime(Color color) const;
};
