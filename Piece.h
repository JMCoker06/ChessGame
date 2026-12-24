#pragma once
#include <vector>
#include "Types.h"

class Board;  // forward declaration

class Piece
{
private:
    int row, col;
    Color color;
public:
    Piece(int r, int c, Color color) : row(r), col(c), color(color) {}
    Color getColor() const { return color; }
    int getRow() const { return row; }
    int getCol() const { return col; }
    void setRow(int r) { row = r; }
    void setCol(int c) { col = c; }
    virtual std::vector<Move> getLegalMoves(const Board& board, int row, int col,
                                            Move lastMove = {-1, -1, -1, -1},
                                            bool lastMoveWasTwoSquarePawn = false) const = 0;
    virtual ~Piece() = default;
};