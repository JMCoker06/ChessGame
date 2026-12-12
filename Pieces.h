#pragma once
#include <vector>
#include "Piece.h"

// Derived classes that define specific piece types
class Pawn : public Piece
{
    public:
    Pawn(int r, int c, Color color) : Piece(r, c, color) {}
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};

class Bishop : public Piece
{
    public:
    Bishop(int r, int c, Color color) : Piece(r, c, color) {}
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};

class Knight : public Piece
{
    public:
    Knight(int r, int c, Color color) : Piece(r, c, color) {}
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};
class Rook : public Piece
{
    bool hasMoved = false; // for castling logic
    public:
    Rook(int r, int c, Color color) : Piece(r, c, color) {}
    void setHasMoved(bool moved) { hasMoved = moved; }
    bool getHasMoved() const { return hasMoved; }
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};

class Queen : public Piece
{
    public:
    Queen(int r, int c, Color color) : Piece(r, c, color) {}
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};

class King : public Piece
{
    bool hasMoved = false; // for castling logic
    public:
    King(int r, int c, Color color) : Piece(r, c, color) {}
    void setHasMoved(bool moved) { hasMoved = moved; }
    bool getHasMoved() const { return hasMoved; }
    std::vector<Move> getLegalMoves(const Board& board, int row, int col, Move lastMove, bool lastMoveWasTwoSquarePawn) const override;
};