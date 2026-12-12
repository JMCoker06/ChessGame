#pragma once
class Piece;    //MoveRecord uses Piece* so forward declare first
enum class Color { White, Black };
struct Move // allows the player to be able to move their pieces in-game
{
    int fromRow, fromCol;
    int toRow, toCol;
};

struct MoveRecord
{
    Move move;
    Piece* capturedPiece; // nullptr if no capture
    bool wasEnPassant;
    int enPassantCapturedRow; // row of pawn captured
    int enPassantCapturedCol;
    int previousHalfMoveClock;
    bool wasPromotion;
    Piece* originalPawn; // pawn before promotion
    Color colorBeforeMove;
    Move previousLastMove; // restores Game's lastMove state
    bool previousLastMoveWasTwoSquarePawn;
    bool pieceHadMovedBefore; // King/Rook hasMoved flag restoration 
    bool wasCastle;
    bool rookHadMovedBefore;
};