#include "Game.h"
#include "AI.h"
#include <iostream>
#include <string>
using namespace std;

int main()
{
    cout << "Welcome to Chess!\n";
    cout << "Play against: (1) Human (2) CPU\n";
    int choice;
    cin >> choice;

    Game game;

    // Timer prompt
    cout << "Enable timer? (1) Yes (2) No\n";
    int timerChoice;
    cin >> timerChoice;
    if (timerChoice == 1)
    {
        //cout << "Enter time per side in minutes: ";
        //int minutes
        //cin >> minutes;
        //game.enableTimer(minutes * 60);
        cout << "\nSelect time control:\n";
        cout << "(1) Bullet - 1 minute\n";
        cout << "(2) Blitz - 5 minutes\n";
        cout << "(3) Rapid - 10 minutes\n";
        cout << "(4) Classical - 30 minutes\n";
        cout << "(5) Custom\n";

        int timeChoice;
        cin >> timeChoice;

        int seconds = 0;
        switch (timeChoice)
        {
            case 1: seconds = 60;
                    cout << "Bullet selected: 1 minute per side\n";
                    break;
            case 2: seconds = 300;
                    cout << "Blitz selected: 5 minutes per side\n";
                    break;
            case 3: seconds = 600;
                    cout << "Rapid selected: 10 minutes per side\n";
                    break;
            case 4: seconds = 1800;
                    cout << "Classical selected: 30 minutes per side\n";
                    break;
            case 5:
                cout << "Enter time per side in minutes: ";
                int minutes;
                cin >> minutes;
                seconds = minutes * 60;
                cout << "Custom time set: " << minutes << " minutes per side\n";
                break;
            default:
                cout << "Invalid choice, defaulting to 10 minutes.\n";
                seconds = 600;
                break;
        }
        game.enableTimer(seconds);
    }
    
    // AI setup
    AI* ai = nullptr;
    Color aiColor = Color::Black;
    if (choice == 2)
    {
       // Difficulty
       cout << "\nSelect difficulty:\n";
       cout << "(1) Easy\n";
       cout << "(2) Medium\n";
       cout << "(3) Hard\n";
       cout << "(4) Expert\n";
       int difficulty;
       cin >> difficulty;

       int depth = 0;
       switch (difficulty)
       {
            case 1: depth = 1;
                    cout << "Easy selected.\n";
                    break;
            case 2: depth = 3;
                    cout << "Medium selected.\n";
                    break;
            case 3: depth = 4;
                    cout << "Hard selected.\n";
                    break;
            case 4: depth = 5;
                    cout << "Expert selected.\n";
                    cout << "Warning: Expert mode may take several seconds per move.\n";
                    break;
            default: depth = 3;
                    cout << "Invalid choice, defaulting to Medium.\n";
                    break;
       }
       cout << "Play as: (1) White (2) Black\n";
       int colorChoice;
       cin >> colorChoice;
       aiColor = (colorChoice == 2) ? Color::White : Color::Black;

       ai = new AI(aiColor, depth);
       game.setAIMode(aiColor);
    }

    game.printBoard();

    while (!game.isGameOver())
    {
        // CPU turn
        if (ai != nullptr && game.getCurrentTurn() == aiColor)
        {
            cout << "CPU is thinking...\n";
            game.startTurnTimer();
            Move m = ai->getBestMove(game);
            if (!game.checkTimeAndDeductElapsed())
                break;
            game.movePiece(m.fromRow, m.fromCol, m.toRow, m.toCol, 'Q');
            game.printBoard();
            game.printMoveHistory();
            continue;
        }

        // Human turn
        string fromInput, toInput;
        game.startTurnTimer();

        cout << "\nEnter piece to move (e.g. e2), or 'quit': ";
        cin >> fromInput;
        if (fromInput == "quit") break;
        if (!game.isValidInput(fromInput))
        {
            cout << "Invalid input. Use a letter a-h and a number 1-8.\n";
            continue;
        }
        auto [fromRow, fromCol] = game.notationToCoords(fromInput);
        Piece* piece = game.getPieceAt(fromRow, fromCol);
        if (!piece)
        {
            cout << "No piece at " << fromInput << ".\n";
            continue;
        }
        if (piece->getColor() != game.getCurrentTurn())
        {
            cout << "That's not your piece.\n";
            continue;
        }

        cout << "Enter destination (e.g. e4): ";
        cin >> toInput;
        if (toInput == "quit") break;
        if (!game.isValidInput(toInput))
        {
            cout << "Invalid input. Use a letter a-h and a number 1-8.\n";
            continue;
        }
        auto [toRow, toCol] = game.notationToCoords(toInput);

        if (!game.checkTimeAndDeductElapsed())
            break;

        if (!game.movePiece(fromRow, fromCol, toRow, toCol))
        {
            cout << "Illegal move. Try again.\n";
            continue;
        }
        game.printBoard();
        game.printMoveHistory();
    }

    delete ai;
    return 0;
}