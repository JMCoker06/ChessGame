#pragma once
#include "Game.h"

class AI
{
    Color aiColor;
    int searchDepth;

    int minimax(Game& game, int depth, int alpha, int beta, bool maximizing);
    int evaluateBoard(const Game& game) const;

public:
    AI(Color color, int depth) : aiColor(color), searchDepth(depth) {}
    Move getBestMove(Game& game);
};