#pragma once

struct Move {
    int fromRow, fromCol, toRow, toCol;

    Move() : fromRow(-1), fromCol(-1), toRow(-1), toCol(-1) {}
    Move(int fr, int fc, int tr, int tc)
        : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc) {}
};
