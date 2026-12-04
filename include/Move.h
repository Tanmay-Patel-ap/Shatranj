#pragma once

struct Move {
    int fromRow, fromCol, toRow, toCol;
    char promotion;

    Move() : fromRow(-1), fromCol(-1), toRow(-1), toCol(-1), promotion('\0') {}
    Move(int fr, int fc, int tr, int tc, char promo = '\0')
        : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc), promotion(promo) {}
};
