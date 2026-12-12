#pragma once
#include <memory>
#include "Piece.h"

//Defining Board class
class Board
{
    private:
    std::unique_ptr<Piece> squares[8][8];
    public:
    Board();
    Piece* getPiece(int row, int col) const;
    void setPiece(int row, int col, Piece* piece);
    Piece* releasePiece(int row, int col); // for temporarily taking ownership away without deleting
    void print() const;
};
