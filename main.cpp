#include <iostream>
#include <vector>
#include <string>
#include <memory> // for unique_ptr
#include <cstddef> // for nullptr
#include <optional> // represents "no move"
#include <stdexcept> // for bounds checking exceptions
#include <cstdlib> // for nullptr support
#include <climits> // for additional compatibility
#include <map> 
#include <chrono> 
using namespace std;
//Forward declarations
class Piece;
class Square;
class Board;
//Defining Square class 
class Square
{
    private:
    Piece* piece = nullptr;
    bool isLight; // true = light square, false = dark square
    public:
    Square(bool light) : isLight(light) {}
    Piece* getPiece() const { return piece; }
    void setPiece(Piece* p) { piece = p; }
    bool getIsLight() const { return isLight; }
};

int main()
{
    cout << "Welcome to Chess!\n";
    cout << "Play against: (1) Human or (2) CPU\n";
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
        cout << "(1) Bullet - 1 minute\n"
        cout << "(2) Blitz - 5 minutes\n"
        cout << "(3) Rapid - 10 minutes\n"
        cout << "(4) Classical - 30 minutes\n"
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
    game.printBoard();
    AI* ai = nullptr;
    if (choice == 2)
    {
       void setAIMode(Color color)
       {
            isAIGame = true;
            aiColor = color;
       }  
       // Difficulty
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
            case 3: depth = 5;
                    cout << "Hard selected.\n";
                    break;
            case 4: depth = 7;
                    cout << "Expert selected.\n";
                    cout << "Warning: Expert mode may take several seconds per move.\n"
                    break;
            default: depth = 3;
                    cout << "Invalid choice, defaulting to Medium.\n";
                    break;
       }
       cout << "Color: (1) White or (2) Black\n";
       int color_choice;
       cin >> color_choice;
       if (color_choice == 1)
       {
            ai = new AI(Color::Black, depth); 
            game.setAIMode(Color::Black);
       }
       else if (color_choice == 2)
       {
            ai = new AI(Color::White, depth)
            game.setAIMode(Color::White);
       }
    }
    while (!game.isGameOver) // using getter
    {
        // Human turn
        string fromInput, toInput;
        while (true)
        {
            cout << "\nEnter move, or 'quit' to end match: ";
            cin >> fromInput;
            if (fromInput == "quit") 
            {
                game.setGameOver();
                break;
            }    
            if (!game.isValidInput(fromInput))
            {
                cout << "Invalid input '" << fromInput << "'. "
                << "Use a letter (a-h) followed by a number (1-8), e.g. e4\n";
                continue;
            }
            break;
            if (toInput == fromInput)
            {
                cout << "Destination is the same as origin. Try again.\n";
                continue;
            }
            break;
            if (!game.checkTimeAndDeductElapsed())
            break;
        }
        if (game.isGameOver()) break;

        game.startTurnTimer();

        auto [fromRow, fromCol] = game.notationToCoords(fromInput);
        auto[toRow, toCol] = game.notationToCoords(toInput);

        if (!game.checkTimeAndDeductElapsed())
            break;
        
        if (!game.movePiece(fromRow, fromCol, toRow, toCol))
        {
            cout << "Invalid move, try again.\n";
            continue;
        }
        game.printBoard();
        game.printMoveHistory();

        if (game.isGameOver()) break;
        // CPU turn
        if (ai != nullptr)
        {
            game.startTurnTimer();
            cout << "CPU is thinking...\n";
            Move aiMove = ai->getBestMove(game);
            game.movePiece(aiMove.fromRow, aiMove.fromCol, aiMove.toRow, aiMove.toCol);
            game.checkTimeAndDeductElapsed();
            game.printBoard();
            game.printMoveHistory();
        }
    }
    delete ai;
    return 0;
}