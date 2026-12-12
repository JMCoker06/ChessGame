#pragma once
#include <vector>
#include <string>
#include <map>
#include <chrono>
#include <utility>
#include "Board.h"

class Game
{
    private:
    Board board;    // using the Board class
    Color currentTurn;
    Move lastMove;
    bool lastMoveWasTwoSquarePawnPush = false; // for en passant logic
    std::vector<MoveRecord> moveHistory;
    std::vector<std::string> moveNotationHistory;
    std::map<std::string, int> positionHistory;
    bool gameOver = false;
    Color aiColor = Color::Black;
    bool isAIGame = false;
    bool timerEnabled = false;
    std::chrono::seconds whiteTimeRemaining;
    std::chrono::seconds blackTimeRemaining;
    std::chrono::steady_clock::time_point turnStartTime;
    int halfMoveClock = 0; // resets on pawn move or capture
    
    public:
    Game();
    ~Game();
    void initializeBoard();
    void printBoard() const;
    void printMoveHistory() const;
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol, char promotionChoice = 'Q', bool simulate = false);
    void undoMove();
    std::string moveToNotation(Piece* piece, const Move& move, bool isCapture,
    bool isEnPassant, bool isCastle, bool isPromotion, char promotionChoice) const;
    bool canCastle(Color color, bool kingside) const;
    bool isInCheck(Color color) const;
    bool isSquareAttacked(int row, int col, Color attackerColor) const;
    bool isInsufficientMaterial() const;
    bool isThreefoldRepetition() const;
    bool isFiftyMoveRule() const;
    bool isValidInput(const std::string& input) const;
    std::pair<int, int> notationToCoords(const std::string& input) const;
    void checkGameState();
    void enableTimer(int secondsPerSide);
    void startTurnTimer();
    bool checkTimeAndDeductElapsed(); 
    std::chrono::seconds getTimeRemaining(Color color) const;
    std::vector<Move> filterLegalMoves(Piece* piece, const std::vector<Move>& candidates);
    std::vector<Move> getAllLegalMoves(Color color);
    Piece* getPieceAt(int row, int col) const;
    std::string getPositionKey() const; 
    
    void setAIMode(Color color) { isAIGame = true; aiColor = color; } 
    Color getCurrentTurn() const {return currentTurn; }
    void setGameOver() {gameOver = true;}
    bool isGameOver () const { return gameOver; }
};