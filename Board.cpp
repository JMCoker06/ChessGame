#include "Board.h"
#include "Pieces.h" // for the dynamic_casts in print()
#include <iostream>
#include <cctype> // tolower
using namespace std;

Board::Board()
{
    // Initialize the board with nullptrs (empty squares)
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            squares[r][c] = nullptr;
        }
    }
}

Piece *Board::getPiece(int row, int col) const
{
    return squares[row][col].get(); //extracts raw pointer from unique_ptr
}

void Board::setPiece(int row, int col, Piece* piece)
{
    squares[row][col].reset(piece); // transfer ownership to unique ptr
}

Piece* Board::releasePiece(int row, int col)
{
    return squares[row][col].release(); // gives up ownership without deleting
}

void Board::print() const
{
    for (int r = 0; r < 8; r++)
    {
        cout << 8 - r << " ";
        for (int c = 0; c < 8; c++)
        {
            Piece* piece = getPiece(r, c);
            if (piece)
            {
                char symbol = '?';
                if      (dynamic_cast<Pawn*>(piece))   symbol = 'P';
                else if (dynamic_cast<Rook*>(piece))   symbol = 'R';
                else if (dynamic_cast<Knight*>(piece)) symbol = 'N';
                else if (dynamic_cast<Bishop*>(piece)) symbol = 'B';
                else if (dynamic_cast<Queen*>(piece))  symbol = 'Q';
                else if (dynamic_cast<King*>(piece))   symbol = 'K';
                if (piece->getColor() == Color::Black)
                    symbol = tolower(symbol);
                cout << symbol << " ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << "\n";
    }
    cout << "  a b c d e f g h\n";
}