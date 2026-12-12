#include "AI.h"
#include "Pieces.h"
#include <climits>
#include <algorithm>
using namespace std;

int AI::evaluateBoard(const Game& game) const
{
    int score = 0;
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* p = game.getPieceAt(r, c);
            if (!p) continue;

            int v = 0;
            if      (dynamic_cast<Pawn*>(p))   v = 100;
            else if (dynamic_cast<Knight*>(p)) v = 300;
            else if (dynamic_cast<Bishop*>(p)) v = 300;
            else if (dynamic_cast<Rook*>(p))   v = 500;
            else if (dynamic_cast<Queen*>(p))  v = 900;

            score += (p->getColor() == aiColor) ? v : -v;
        }
    }
    return score;
}

int AI::minimax(Game& game, int depth, int alpha, int beta, bool maximizing)
{
    Color toMove = maximizing ? aiColor
                              : (aiColor == Color::White ? Color::Black : Color::White);
    vector<Move> moves = game.getAllLegalMoves(toMove);

    if (depth == 0 || moves.empty())
        return evaluateBoard(game);

    if (maximizing)
    {
        int best = INT_MIN;
        for (const Move& m : moves)
        {
            game.movePiece(m.fromRow, m.fromCol, m.toRow, m.toCol, 'Q', true);
            best = max(best, minimax(game, depth - 1, alpha, beta, false));
            game.undoMove();
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }

    int best = INT_MAX;
    for (const Move& m : moves)
    {
        game.movePiece(m.fromRow, m.fromCol, m.toRow, m.toCol, 'Q', true);
        best = min(best, minimax(game, depth - 1, alpha, beta, true));
        game.undoMove();
        beta = min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

Move AI::getBestMove(Game& game)
{
    vector<Move> moves = game.getAllLegalMoves(aiColor);
    Move bestMove = moves[0];
    int bestScore = INT_MIN;
    for (const Move& m : moves)
    {
        game.movePiece(m.fromRow, m.fromCol, m.toRow, m.toCol, 'Q', true);
        int score = minimax(game, searchDepth - 1, INT_MIN, INT_MAX, false);
        game.undoMove();
        if (score > bestScore) { bestScore = score; bestMove = m; }
    }
    return bestMove;
}