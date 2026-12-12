#include "Game.h"
#include "Pieces.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <algorithm>
using namespace std;

Game::Game() : currentTurn(Color::White), lastMove{0, 0, 0, 0}, lastMoveWasTwoSquarePawnPush(false), 
whiteTimeRemaining(chrono::seconds(600)), blackTimeRemaining(chrono::seconds(600))
{
    initializeBoard();
}

Game::~Game()
{
    // Destructor logic if needed (e.g., cleanup)
}

void Game::initializeBoard()
{
    // Implementation for initializing the board
    //Black Pieces
    board.setPiece(0, 0, new Rook(0, 0, Color::Black));
    board.setPiece(0, 1, new Knight(0, 1, Color::Black));
    board.setPiece(0, 2, new Bishop(0, 2, Color::Black));
    board.setPiece(0, 3, new Queen(0, 3, Color::Black));
    board.setPiece(0, 4, new King(0, 4, Color::Black));
    board.setPiece(0, 5, new Bishop(0, 5, Color::Black));
    board.setPiece(0, 6, new Knight(0, 6, Color::Black));
    board.setPiece(0, 7, new Rook(0, 7, Color::Black));
    for (int c = 0; c < 8; c++)
    {
        board.setPiece(1, c, new Pawn(1, c, Color::Black));
    }

    //White Pieces
    board.setPiece(7, 0, new Rook(7, 0, Color::White));
    board.setPiece(7, 1, new Knight(7, 1, Color::White));
    board.setPiece(7, 2, new Bishop(7, 2, Color::White));
    board.setPiece(7, 3, new Queen(7, 3, Color::White));
    board.setPiece(7, 4, new King(7, 4, Color::White));
    board.setPiece(7, 5, new Bishop(7, 5, Color::White));
    board.setPiece(7, 6, new Knight(7, 6, Color::White));
    board.setPiece(7, 7, new Rook(7, 7, Color::White));
    for (int c = 0; c < 8; c++)
    {
        board.setPiece(6, c, new Pawn(6, c, Color::White));
    }
}

void Game::printBoard() const
{
    board.print();

    auto formatTime = [](chrono::seconds s)
    {
        int totalSeconds = max(0, (int)s.count());
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;
        return to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + to_string(seconds);
    };
    if (timerEnabled)
    {   
        cout << "White time: " << formatTime(whiteTimeRemaining) << "\n";
        cout << "Black time: " << formatTime(blackTimeRemaining) << "\n";

    }
}
void Game::printMoveHistory() const
{
    if (moveNotationHistory.empty())
    {
        cout << "No moves yet.\n";
        return;
    }

    cout << "\n--- Move History ---\n";
    for (int i = 0; i < (int)moveNotationHistory.size(); i++)
    {
        // Print move number
        if (i % 2 == 0)
            cout << (i / 2 + 1) << ". ";

        cout << moveNotationHistory[i];

        // Separate white and black moves with tab, 
        // add newline after full moves
        if (i % 2 == 0)
            cout << "\t";
        else
            cout << "\n"; 
    }

    // If game ended on White's move, add a newline
    if (moveNotationHistory.size() % 2 != 0)
        cout << "\n";

        cout << "-------------\n";
}

bool Game::movePiece(int fromRow, int fromCol, int toRow, int toCol, char promotionChoice, bool simulate)
{
    Piece* piece = board.getPiece(fromRow, fromCol);
    if (piece == nullptr || piece->getColor() != currentTurn)
        return false;

    vector<Move> candidates = piece->getLegalMoves(board, fromRow, fromCol, lastMove, lastMoveWasTwoSquarePawnPush);
    vector<Move> legalMoves = filterLegalMoves(piece, candidates);
    if (dynamic_cast<King*>(piece))
    {
        int row = (currentTurn == Color::White) ? 7 : 0;
        if (fromRow == row && fromCol == 4)
        {
            if (canCastle(currentTurn, true))
                legalMoves.push_back({row, 4, row, 6});
            if (canCastle(currentTurn, false))
                legalMoves.push_back({row, 4, row, 2});
        }
    }

    for (const Move& move : legalMoves)
    {
        if (move.toRow != toRow || move.toCol != toCol)
            continue;

        MoveRecord record{};   // {} zero-initializes every field
        record.move = move;
        record.previousLastMove = lastMove;
        record.previousLastMoveWasTwoSquarePawn = lastMoveWasTwoSquarePawnPush;
        record.colorBeforeMove = currentTurn;
        record.previousHalfMoveClock = halfMoveClock;
        record.wasCastle = (dynamic_cast<King*>(piece) != nullptr && abs(toCol - fromCol) == 2);
    
        bool isEnPassant = dynamic_cast<Pawn*>(piece) != nullptr &&
                           fromCol != toCol && board.getPiece(toRow, toCol) == nullptr;
        record.wasEnPassant = isEnPassant;

        if (isEnPassant)
        {
            record.enPassantCapturedRow = fromRow;
            record.enPassantCapturedCol = toCol;
            record.capturedPiece = board.releasePiece(fromRow, toCol);
        }
        else
        {
            record.capturedPiece = board.releasePiece(toRow, toCol);
        }

        // 50-move clock
        if (dynamic_cast<Pawn*>(piece) || record.capturedPiece != nullptr)
            halfMoveClock = 0;
        else
            halfMoveClock++;

        King* kingPtr = dynamic_cast<King*>(piece);
        Rook* rookPtr = dynamic_cast<Rook*>(piece);
        if (kingPtr) record.pieceHadMovedBefore = kingPtr->getHasMoved();
        else if (rookPtr) record.pieceHadMovedBefore = rookPtr->getHasMoved();

        board.releasePiece(fromRow, fromCol);
        board.setPiece(toRow, toCol, piece);
        piece->setRow(toRow);
        piece->setCol(toCol);

        if (kingPtr) kingPtr->setHasMoved(true);
        if (kingPtr && abs(toCol - fromCol) == 2)
        {
            bool kingside = (toCol == 6);
            int rookFrom = kingside ? 7 : 0;
            int rookTo   = kingside ? 5 : 3;
            Piece* rook = board.releasePiece(fromRow, rookFrom);
            board.setPiece(fromRow, rookTo, rook);
            rook->setCol(rookTo);
            if (Rook* r = dynamic_cast<Rook*>(rook)) r->setHasMoved(true);
        }
        if (rookPtr) rookPtr->setHasMoved(true);

        char choice = promotionChoice;
        if (dynamic_cast<Pawn*>(piece) && (toRow == 0 || toRow == 7))
        {
            if (!simulate && !(isAIGame && currentTurn == aiColor))
            {
                cout << "Promote pawn to (Q)ueen, (R)ook, (B)ishop, or (N)ight: ";
                cin >> choice;
            }
            Piece* promoted = nullptr;
            switch (toupper(choice))
            {
                case 'R': promoted = new Rook(toRow, toCol, piece->getColor());   break;
                case 'B': promoted = new Bishop(toRow, toCol, piece->getColor()); break;
                case 'N': promoted = new Knight(toRow, toCol, piece->getColor()); break;
                default:  promoted = new Queen(toRow, toCol, piece->getColor());  choice = 'Q'; break;
            }
            record.wasPromotion = true;
            record.originalPawn = piece;
            board.releasePiece(toRow, toCol);   // keep the pawn alive for undo
            board.setPiece(toRow, toCol, promoted);
        }

        lastMove = move;
        lastMoveWasTwoSquarePawnPush = dynamic_cast<Pawn*>(piece) != nullptr &&
                                       abs(move.toRow - move.fromRow) == 2;
        currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
        moveHistory.push_back(record);
        positionHistory[getPositionKey()]++;
        
        string notation;
        if (!simulate)
        {
            notation = moveToNotation(piece, move, record.capturedPiece != nullptr,
                                        record.wasEnPassant, record.wasCastle, record.wasPromotion, choice);
            if (isInCheck(currentTurn))
                notation += getAllLegalMoves(currentTurn).empty() ? '#' : '+';
        }
        moveNotationHistory.push_back(notation);

        if (!simulate)
            checkGameState();
        return true;
    }
    return false;
}

void Game::undoMove()
{
    if (moveHistory.empty()) return;
    
    string key = getPositionKey();
    if (--positionHistory[key] <= 0)
        positionHistory.erase(key);
    if (!moveNotationHistory.empty())
        moveNotationHistory.pop_back();
    MoveRecord record = moveHistory.back();
    moveHistory.pop_back();
    Move m = record.move;
    // Get piece that is currently sitting at destination
    Piece* movedPiece = board.releasePiece(m.toRow, m.toCol);
    if (record.wasPromotion)
    {
        delete movedPiece;
        movedPiece = record.originalPawn;
    }

    board.setPiece(m.fromRow, m.fromCol, movedPiece);
    movedPiece->setRow(m.fromRow);
    movedPiece->setCol(m.fromCol);
    // Restore hasMoved flag
    if (King* k = dynamic_cast<King*>(movedPiece))
    {
        k->setHasMoved(record.pieceHadMovedBefore);
    }
    if (record.wasCastle)
    {
        bool kingside = (m.toCol == 6);
        int rookFrom = kingside ? 7 : 0;
        int rookTo   = kingside ? 5 : 3;
        Piece* rook = board.releasePiece(m.fromRow, rookTo);
        board.setPiece(m.fromRow, rookFrom, rook);
        rook->setCol(rookFrom);
        if (Rook* r = dynamic_cast<Rook*>(rook)) r->setHasMoved(false);
    }
    if (Rook* r = dynamic_cast<Rook*>(movedPiece))
    {
        r->setHasMoved(record.pieceHadMovedBefore);
    }
    // Restore captured piece
    if (record.wasEnPassant)
    {
        // Captured pawn back to original square
        board.setPiece(record.enPassantCapturedRow, record.enPassantCapturedCol, record.capturedPiece);
        board.setPiece(m.toRow, m.toCol, nullptr);     
    }
    else
    {
        // Normal capture (or nullptr if no capture) goes back to destination
        board.setPiece(m.toRow, m.toCol, record.capturedPiece);
    }

    // Restore game state
    currentTurn = record.colorBeforeMove;
    lastMove = record.previousLastMove;
    lastMoveWasTwoSquarePawnPush = record.previousLastMoveWasTwoSquarePawn;
    halfMoveClock = record.previousHalfMoveClock;
}

string Game::moveToNotation(Piece* piece, const Move& move, bool isCapture, 
    bool isEnPassant, bool isCastle, bool isPromotion, char promotionChoice) const
{
    // Handle castling separately
    if (isCastle)
    {
        return (move.toCol == 6) ? "O-O" : "O-O-O"; // kingside or queenside
    }

    string notation = "";

    // Piece letter
    if      (dynamic_cast<const Knight*>(piece)) notation += 'N';
    else if (dynamic_cast<const Bishop*>(piece)) notation += 'B';
    else if (dynamic_cast<const Rook*>(piece))  notation += 'R';
    else if (dynamic_cast<const Queen*>(piece)) notation += 'Q';
    else if (dynamic_cast<const King*>(piece))  notation += 'K';

    // Capture symbol
    if (isCapture || isEnPassant)
    {
        if (dynamic_cast<const Pawn*>(piece))
            notation += (char)('a' + move.fromCol);
        notation += 'x';
    }
    // Destination square
    notation += (char)('a' + move.toCol);
    notation += (char)('0' + (8 - move.toRow));

    // En passant annotation
    if (isEnPassant)
        notation += " e.p ";

    // Promotion annotation
    if (isPromotion)
    {
        notation += '=';
        notation += toupper(promotionChoice);
    }
    return notation;
}

vector<Move> Game::filterLegalMoves(Piece* piece, const vector<Move>& candidates)
{
    vector<Move> legal;
    for (const Move& m : candidates)
    {
        // Release ownership without deleting anything
        Piece* captured = board.releasePiece(m.toRow, m.toCol);
        board.releasePiece(m.fromRow, m.fromCol);

        // Simulate the move
        board.setPiece(m.toRow, m.toCol, piece);
        board.setPiece(m.fromRow, m.fromCol, nullptr);
        piece->setRow(m.toRow);
        piece->setCol(m.toCol);

        

        if (!isInCheck(piece->getColor()))
            legal.push_back(m);

        // Undo the move
        board.releasePiece(m.toRow, m.toCol);
        board.setPiece(m.fromRow, m.fromCol, piece);
        board.setPiece(m.toRow, m.toCol, captured);
        piece->setRow(m.fromRow);
        piece->setCol(m.fromCol);
    }
    return legal;
}

vector<Move> Game::getAllLegalMoves(Color color)
{
    vector<Move> allLegalMoves;
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* piece = board.getPiece(r, c);
            if (piece && piece->getColor() == color)
            {
                vector<Move> candidates = piece->getLegalMoves(board, r, c, lastMove, lastMoveWasTwoSquarePawnPush);
                vector<Move> legalMoves = filterLegalMoves(piece, candidates);
                allLegalMoves.insert(allLegalMoves.end(), legalMoves.begin(), legalMoves.end());
            }
        }
    }
    int row = (color == Color::White) ? 7 : 0;
    if (canCastle(color, true))
        allLegalMoves.push_back({row, 4, row, 6});
    if (canCastle(color, false))
        allLegalMoves.push_back({row, 4, row, 2});
    return allLegalMoves;
}


Piece* Game::getPieceAt(int row, int col) const
{
    return board.getPiece(row, col);
}

bool Game::canCastle(Color color, bool kingside) const
{
    // Castling logic here
    int row = (color == Color::White) ? 7 : 0;
    int kingCol = 4;
    int rookCol = kingside ? 7 : 0;
    // Check if the king and the rook involved have not moved
    King* king = dynamic_cast<King*>(board.getPiece(row, kingCol));
    Rook* rook = dynamic_cast<Rook*>(board.getPiece(row, rookCol));
    if (!king || !rook || king->getHasMoved() || rook->getHasMoved())
    {
        return false;
    }
    // Check if the squares between them are empty
    int startCol = min(kingCol, rookCol);
    int endCol = max(kingCol, rookCol);
    for (int col = startCol + 1; col < endCol; col++)
    {
        if (board.getPiece(row, col))
        {
            return false;
        }
    }
    // Check if the king is not in check, and does not pass through or end up in check
    if (isInCheck(color))
    {
        return false;
    }
    // Simulate the king moving through the squares it would pass through during castling
    // King may not pass through or land on an attacked square
    int step = kingside ? 1 : -1;
    Color enemy = (color == Color::White) ? Color::Black : Color::White;
    for (int i = 1; i <= 2; i++)
    {
        if (isSquareAttacked(row, kingCol + step * i, enemy))
            return false;
    }
    return true;
}


bool Game::isInCheck(Color color) const
{
    // Check detection logic here
    // This would involve checking if the king of the given color is under attack by any enemy pieces
    // Find King's position
    int kingRow = -1, kingCol = -1;
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* piece = board.getPiece(r, c);
            if (piece && piece->getColor() == color)
            {
                King* king = dynamic_cast<King*>(piece);
                if (king)
                {
                    kingRow = r;
                    kingCol = c;
                    break;
                }
            }
        }
        if (kingRow != -1) break;
    }
    // Check if any enemy piece can attack the King's square
    return isSquareAttacked(kingRow, kingCol, (color == Color::White) ? Color::Black : Color::White);
}

bool Game::isSquareAttacked(int row, int col, Color attackerColor) const
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* piece = board.getPiece(r, c);
            if (!piece || piece->getColor() != attackerColor)
                continue;

            // Pawns attack diagonally only, never straight ahead
            if (dynamic_cast<Pawn*>(piece))
            {
                int dir = (attackerColor == Color::White) ? -1 : 1;
                if (r + dir == row && (c - 1 == col || c + 1 == col))
                    return true;
                continue;
            }

            vector<Move> moves = piece->getLegalMoves(board, r, c, lastMove, lastMoveWasTwoSquarePawnPush);
            for (const Move& move : moves)
            {
                if (move.toRow == row && move.toCol == col)
                    return true;
            }
        }
    }
    return false;
}

bool Game::isInsufficientMaterial() const
{
    vector<Piece*> whitePieces;
    vector<Piece*> blackPieces;

    for (int r = 0; r < 8; r++)
    {
        // Collecting remaining pieces for both sides
        for (int c = 0; c < 8; c++)
        {
            Piece* p = board.getPiece(r, c);
            if (!p) continue;

            if (p->getColor() == Color::White)
                whitePieces.push_back(p);
            else
                blackPieces.push_back(p);
        }
    }
    // King vs King
    if (whitePieces.size() == 1 && blackPieces.size() == 1)
        return true;
    // King + minor piece vs King
    if (whitePieces.size() == 1 && blackPieces.size() == 2)
    {
        for (Piece* p : blackPieces)
            if (dynamic_cast<Knight*>(p) || dynamic_cast<Bishop*>(p))
                return true;
        
    }
    if (blackPieces.size() == 1 && whitePieces.size() == 2)
    {
        for (Piece* p : whitePieces)
            if (dynamic_cast<Knight*>(p) || dynamic_cast<Bishop*>(p))
                return true;
    }
    // King + Bishop vs King + Bishop (same color squares)
    if (whitePieces.size() == 2 && blackPieces.size() == 2)
    {
        Bishop* whiteBishop = nullptr;
        Bishop* blackBishop = nullptr;
        
        for (Piece* p : whitePieces)
            if (Bishop* b = dynamic_cast<Bishop*>(p))
                whiteBishop = b;
        for (Piece* p : blackPieces)
            if (Bishop* b = dynamic_cast<Bishop*>(p))
                blackBishop = b;

        if (whiteBishop && blackBishop)
        {
            // Bishops are on same color squares if
            // (row + col) % 2 is the same for both
            bool whiteOnLight = (whiteBishop->getRow() + whiteBishop->getCol()) % 2 == 0;
            bool blackOnLight = (blackBishop->getRow() + blackBishop->getCol()) % 2 == 0;
        
            if (whiteOnLight == blackOnLight)
                return true;
        }
    }
    return false;
}

bool Game::isThreefoldRepetition() const
{
    string currentKey = getPositionKey();
    auto it = positionHistory.find(currentKey);
    return it != positionHistory.end() && it->second >= 3;
}

bool Game::isFiftyMoveRule() const
{
    return halfMoveClock >= 100;
}

bool Game::isValidInput(const string& input) const
{
    if (input.length() != 2)
        return false;
    if (input[0] < 'a' || input[0] > 'h')
        return false;
    if (input[1] < '1' || input[1] > '8')
        return false;

    return true;
}

pair<int, int> Game::notationToCoords(const string& input) const
{
    int col = input[0] - 'a';
    int row = 8 - (input[1] - '0');
    return {row, col};
}

void Game::checkGameState()
{
    bool inCheck  = isInCheck(currentTurn);
    bool hasMoves = !getAllLegalMoves(currentTurn).empty();

    if (!hasMoves && inCheck)
    {
        cout << (currentTurn == Color::White ? "Black" : "White") << " wins by checkmate!\n";
        gameOver = true;
    }
    else if (!hasMoves)
    {
        cout << "Stalemate! It's a draw.\n";
        gameOver = true;
    }
    else if (isInsufficientMaterial())
    {
        cout << "Draw by insufficient material!\n";
        gameOver = true;
    }
    else if (isThreefoldRepetition())
    {
        cout << "Draw by threefold repetition!\n";
        gameOver = true;
    }
    else if (isFiftyMoveRule())
    {
        cout << "Draw by 50-move rule!\n";
        gameOver = true;
    }
    else if (inCheck)
    {
        cout << "Check!\n";
    }
}

void Game::enableTimer(int secondsPerSide)
{
    timerEnabled = true;
    whiteTimeRemaining = chrono::seconds(secondsPerSide);
    blackTimeRemaining = chrono::seconds(secondsPerSide);
}

void Game::startTurnTimer()
{
    turnStartTime = chrono::steady_clock::now();
}

bool Game::checkTimeAndDeductElapsed()
{

    if (!timerEnabled) return true;

    auto elapsed = chrono::duration_cast<chrono::seconds>(
        chrono::steady_clock::now() - turnStartTime);

    chrono::seconds& remaining = (currentTurn == Color::White) ? whiteTimeRemaining : blackTimeRemaining;

    remaining -= elapsed;
    if (remaining <= chrono::seconds(0))
    {
        cout << (currentTurn == Color::White ? "White" : "Black")
             << " ran out of time! "
             << (currentTurn == Color::White ? "Black" : "White") << " wins!\n";
        gameOver = true;
        return false;
    }
    return true;
}

chrono::seconds Game::getTimeRemaining(Color color) const
{
    return (color == Color::White) ? whiteTimeRemaining : blackTimeRemaining;
}

string Game::getPositionKey() const
{
    string key;
    // Encoding every square on the board
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* p = board.getPiece(r, c);
            if (p == nullptr)
            {
                key += '.';
            }
            else
            {
                char symbol = '?';
                if      (dynamic_cast<Pawn*>(p))   symbol = 'P';
                else if (dynamic_cast<Rook*>(p))   symbol = 'R';
                else if (dynamic_cast<Knight*>(p)) symbol = 'N';
                else if (dynamic_cast<Bishop*>(p)) symbol = 'B';
                else if (dynamic_cast<Queen*>(p))  symbol = 'Q';
                else if (dynamic_cast<King*>(p))   symbol = 'K';

                if (p -> getColor() == Color::Black)
                    symbol = tolower(symbol);
                key += symbol;
            }
        }
    }
    // Same pieces, different turn = different position
    key += (currentTurn == Color::White) ? 'W' : 'B';

    // Castling rights
    Piece* whiteKing = nullptr, *blackKing = nullptr;
    Piece* whiteKingsideRook = board.getPiece(7, 7);
    Piece* whiteQueensideRook = board.getPiece(7, 0);
    Piece* blackKingsideRook = board.getPiece(0, 7);
    Piece* blackQueensideRook = board.getPiece(0, 0);

    for (int c = 0; c < 8; c++)
    {
        if (King* k = dynamic_cast<King*>(board.getPiece(7, c))) whiteKing = k;
        if (King* k = dynamic_cast<King*>(board.getPiece(0, c))) blackKing = k;
    }

    auto hasMoved = [](Piece* p) -> bool 
    {
        if (King* k = dynamic_cast<King*>(p)) return k->getHasMoved();
        if (Rook* r = dynamic_cast<Rook*>(p)) return r->getHasMoved();
        return true; //treat missing pieces as "moved"
    };

    key += hasMoved(whiteKing) ? '0' : '1';
    key += hasMoved(whiteKingsideRook) ? '0' : '1';
    key += hasMoved(whiteQueensideRook) ? '0' : '1';
    key += hasMoved(blackKing) ? '0' : '1'; 
    key += hasMoved(blackKingsideRook) ? '0' : '1';
    key += hasMoved(blackQueensideRook) ? '0' : '1';

    if (lastMoveWasTwoSquarePawnPush)
    {
        key += 'E';
        key += to_string(lastMove.toCol);
    }
    return key;
}