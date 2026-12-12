#include "Pieces.h"
#include "Board.h"
using namespace std;

vector<Move> Pawn::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const 
{
        vector<Move> moves;
        // Pawn move logic here
        int r = getRow();
        int c = getCol();
        // White moves up the board (which decreases row index)
        // Black moves down the board (which increases row index)
        int direction = (getColor() == Color::White) ? -1 : 1;
        int startRow = (getColor() == Color::White) ? 6 : 1;
        //Move forward one square (if empty)
        int oneStep = r + direction;
        if (oneStep >= 0 && oneStep < 8 && !board.getPiece(oneStep, c))
        {
            moves.push_back({r, c, oneStep, c});
        }
        // Move foward two squares (if empty and on starting row)
        int twoStep = r + 2 * direction;
        if (twoStep >= 0 && twoStep < 8 && r == startRow && !board.getPiece(twoStep, c))
        {
            moves.push_back({r, c, twoStep, c});
        }
        // Diagonal captures (if enemy piece is present)
        int captureRow = r + direction; 
        if (captureRow >= 0 && captureRow < 8)
        {
            // Check left diagonal
            if (c > 0 && board.getPiece(captureRow, c - 1) && board.getPiece(captureRow, c - 1)->getColor() != getColor())
            {
                moves.push_back({r, c, captureRow, c - 1});
            }
            // Check right diagonal
            if (c < 7 && board.getPiece(captureRow, c + 1) && board.getPiece(captureRow, c + 1)->getColor() != getColor())
            {
                moves.push_back({r, c, captureRow, c + 1});
            }
        }
        // En passant (tracks the last move made)
        int enPassantRow = (getColor() == Color::White) ? 3 : 4;
        if (r == enPassantRow && lastMoveWasTwoSquarePawn && lastMove.toRow == r)
        {
            if (lastMove.toCol == c - 1 || lastMove.toCol == c + 1)
            {
                moves.push_back({r, c, r + direction, lastMove.toCol});
            }
        }
        return moves;
}

vector<Move> Bishop::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const
{
        vector<Move> moves;
        int r = getRow();
        int c = getCol();   
        // Bishop move logic here
        // 4 diagonal directions: (row offset, col offset)
        int directions[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
        for (const auto& dir : directions)
        {
            int newRow = r + dir[0];
            int newCol = c + dir[1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                    break;
                }
                newRow += dir[0];
                newCol += dir[1];
            }
        }
        return moves;
}

vector<Move> Knight::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const
{
        vector<Move> moves;
        // Knight move logic here
        int r = getRow();
        int c = getCol();
        // 8 possible knight moves: (row offset, col offset)
        int directions[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};
        for (const auto& dir : directions)
        {
            int newRow = r + dir[0];
            int newCol = c + dir[1];
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                }
            }
        }
        return moves;
}

vector<Move> Rook::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const
{
        vector<Move> moves;
        // Rook move logic here
        int r = getRow();
        int c = getCol();   
        // 4 cardinal directions: (row offset, col offset)
        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int i = 0; i < 4; i++)
        {
            int newRow = r + directions[i][0];
            int newCol = c + directions[i][1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                    break;
                }
                newRow += directions[i][0];
                newCol += directions[i][1];
            }
        }
        return moves;
}

vector<Move> Queen::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const
{
        vector<Move> moves;
        // Queen move logic here
        // Combine the move logic of the Rook and the Bishop
        int r = getRow();
        int c = getCol();
        // 4 cardinal directions: (row offset, col offset)
        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int i = 0; i < 4; i++)
        {
            int newRow = r + directions[i][0];
            int newCol = c + directions[i][1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                    break;
                }
                newRow += directions[i][0];
                newCol += directions[i][1];
            }
        }
        // 4 diagonal directions: (row offset, col offset)
        int diagonalDirections[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
        for (int i = 0; i < 4; i++)
        {
            int newRow = r + diagonalDirections[i][0];
            int newCol = c + diagonalDirections[i][1];
            while (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                    break;
                }
                newRow += diagonalDirections[i][0];
                newCol += diagonalDirections[i][1];
            }
        }
        return moves;
}

vector<Move> King::getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const
{
        vector<Move> moves;
        // King move logic here
        int r = getRow();
        int c = getCol();
        // 8 possible directions: (row offset, col offset)
        int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
        for (int i = 0; i < 8; i++)
        {
            int newRow = r + directions[i][0];
            int newCol = c + directions[i][1];
            if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8)
            {
                if (!board.getPiece(newRow, newCol))
                {
                    moves.push_back({r, c, newRow, newCol});
                }
                else
                {
                    if (board.getPiece(newRow, newCol)->getColor() != getColor())
                    {
                        moves.push_back({r, c, newRow, newCol});
                    }
                }
            }
        }
        return moves;
}
