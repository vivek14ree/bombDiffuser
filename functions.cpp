#include <iostream>
#include <fstream>
#include <cstring>
#include <conio.h>
#include <cstdlib>
#include <chrono>
#include <thread>
#include <windows.h> // required for Sleep()
#include "functions.h"
#include "puzzle.h"

using namespace std;

// Shared global variables
const int eROWS = 10;
const int eCOLS = 20;

const int mROWS = 20;
const int mCOLS = 30;

const int hROWS = 30;
const int hCOLS = 40;

// BOT
int botX;
int botY = 0;
int botDir = 1;

int ePlayerX = 1, ePlayerY = 1;
int mPlayerX = 1, mPlayerY = 1;
int hPlayerX = 1, hPlayerY = 1;

int ebombX = 7, ebombY = 15;
int mbombX = 14, mbombY = 25;
int hbombX = 21, hbombY = 35;

int etimerSeconds = 2000;
int mtimerSeconds = 4000;
int htimerSeconds = 6000;

char currentUser[25];

// ------------------- GAME INTRO -------------------
void gameIntro()
{
    cout << "WELCOME TO THE!";
    cout << "\n############################################";
    cout << "\n#                                          #";
    cout << "\n#          BOMB DIFFUSER GAME              #";
    cout << "\n#                                          #";
    cout << "\n############################################\n";
}

// ------------------- MAIN MENU -------------------
void menuFunc()
{
    int choice;
    do
    {
        cout << "\nMAIN MENU";
        cout << "\n1. Play Game";
        cout << "\n2. Instructions";
        cout << "\n3. Safety Informations";
        cout << "\n4. LeaderBoard";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:

            stgameFunc();
            break;
        case 2:
            instrucFunc();
            break;
        case 3:
            safetyInfo();
            break;
        case 4:
            leaderBoardFunc();
            break;
        case 5:
            cout << "Exiting Game. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 5);
}

void safetyInfo()
{
    system("cls");
    cout << "SAFETY INFORMATION\n";
    cout << "- This is a simulation game\n";
    cout << "- No real explosives involved\n";
    cout << "- Play responsibly\n";
    cout << "\nPress any key to return...";
    _getch();
}

// GAME LEVEL FUNCTIONS

// EASY LEVEL

void easyGameFunc()
{

    resetEasyGame();

    auto start = chrono::steady_clock::now();

    while (true)
    {
        // Calculate remaining time
        auto now = chrono::steady_clock::now();
        int elapsed = chrono::duration_cast<chrono::seconds>(now - start).count();
        int remainingTime = etimerSeconds - elapsed;

        if (remainingTime <= 0)
        {
            system("cls");
            cout << "Bomb exploded!\n";
            cout << "\nPress any key to return to menu...";
            _getch();
            break;
        }

        // Check player movement
        movePlayer(ePlayerX, ePlayerY, eROWS, eCOLS);

        // Draw the map
        drawMap(ePlayerX, ePlayerY, ebombX, ebombY, eROWS, eCOLS, remainingTime);

        if (botHitsPlayer(ePlayerX, ePlayerY))
        {
            start -= chrono::seconds(2);
        }

        // Check if player reached bomb
        if (ePlayerX == ebombX && ePlayerY == ebombY)
        {
            system("cls");

            // PUZZLE FUNCTIONS
            if (playPuzzle(EASY))
            {
                cout << "Bomb diffused successfully! You win!\n";
                int score;
                score = remainingTime * 1;
                updateHighScore(currentUser, score);
                showHighScore(currentUser);
                cout << "\nPress any key to return to menu...";
                _getch();
                break;
            }
            else
            {

                cout << "Bomb exploded!\n";
                cout << "\nPress any key to return to menu...";
                _getch();
                break;
            }
        }

        Sleep(50); // smooth loop
    }
}

// MEDIUM LEVEL

void mediumGameFunc()
{
    resetMediumGame();

    auto start = chrono::steady_clock::now();

    while (true)
    {
        auto now = chrono::steady_clock::now();
        int elapsed = chrono::duration_cast<chrono::seconds>(now - start).count();
        int remainingTime = mtimerSeconds - elapsed;

        if (remainingTime <= 0)
        {
            system("cls");
            cout << "BOMB EXPLODED!\n";
            cout << "Press any key to Return to Menu...";
            _getch();
            break;
        }

        // check player movement
        movePlayer(mPlayerX, mPlayerY, mROWS, mCOLS);

        // DRAW THE MAP
        drawMap(mPlayerX, mPlayerY, mbombX, mbombY, mROWS, mCOLS, remainingTime);

        if (botHitsPlayer(mPlayerX, mPlayerY))
        {
            start -= chrono::seconds(3);
        }
        // CHECK IF PLAYER REACHED THE BOMB
        if (mPlayerX == mbombX && mPlayerY == mbombY)
        {
            system("cls");
            if (playPuzzle(MEDIUM))
            {
                cout << "BOMB DIFFUSED! YOU WIN!\n";
                int score;
                score = remainingTime * 2;
                updateHighScore(currentUser, score);
                showHighScore(currentUser);
                cout << "Press any key to return to Menu...";
                _getch();
                break;
            }

            else
            {
                system("cls");
                cout << "BOMB EXPLODED!\n";
                cout << "Press any key to Return to Menu...";
                _getch();
                break;
            }
        }
        Sleep(50);
    }
}

void hardGameFunc()
{

    resetHardGame();

    auto start = chrono::steady_clock::now();

    while (true)
    {
        auto now = chrono::steady_clock::now();
        int elapsed = chrono::duration_cast<chrono::seconds>(now - start).count();
        int remainingTime = htimerSeconds - elapsed;

        if (remainingTime <= 0)
        {
            system("cls");
        }
        movePlayer(hPlayerX, hPlayerY, hROWS, hCOLS);

        drawMap(hPlayerX, hPlayerY, hbombX, hbombY, hROWS, hCOLS, remainingTime);

        if (botHitsPlayer(hPlayerX, hPlayerY))
        {
            start -= chrono::seconds(5);
        }
        if (hPlayerX == hbombX && hPlayerY == hbombY)
        {
            system("cls");

            // PLAY PUZZLE AFTER REACHING TO BOMB
            if (playPuzzle(HARD))
            {

                cout << "BOMB DISSUSED! YOU WIN\n";

                int score;
                score = remainingTime * 3;
                updateHighScore(currentUser, score);
                showHighScore(currentUser);
                cout << "Press any key to Return to Menu..";
                _getch();
                break;
            }
            else
            {

                cout << "BOMB EXPLODED\n";
                cout << "Press any key to Return to Menu...";
                _getch();
                break;
            }
        }
        Sleep(50);
    }
}
// ------------------- START GAME -------------------
void stgameFunc()
{
    char codename[25], password[50];

    cout << "\nEnter your Code Name: ";
    cin >> codename;
    cout << "Enter Your Password: ";
    int i = 0;
    char ch;

    while ((ch = _getch()) != 13 && i < 49)
    {
        password[i] = ch;
        cout << "*";
        i++;
    }
    password[i] = '\0';

    if (userExists(codename))
    {
        if (loginUser(codename, password))
        {
            strcpy(currentUser, codename);

            cout << "\nLogin Successful! Starting Game...\n";
            playerTypeFunc();
        }
        else
        {
            cout << "\nIncorrect Password. Access Denied.\n";
        }
    }
    else
    {
        char choice;
        cout << "\nUser Not Found. Register? (y/n): ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y')
        {
            registerUser(codename, password);
        }
        else
        {
            cout << "Exiting...\n";
        }
    }
}

// PLAYER TYPE FUNCTIONS

void playerTypeFunc()
{

    cout << "\n1.Solo - Single Player";
    cout << "\n2.Duo - MultiPlayer";
    cout << "Enter Your Choice";
    int choice;
    cin >> choice;
    if (choice == 1)
    {
        levelFunc();
    }
    else if (choice == 2)
    {
        cout << "\n 1. Bot";
        cout << "\n 2. Friends";
        int mChoice;
        cin >> mChoice;
        if (mChoice == 1)
        {
            levelFunc();
        }

        else if (mChoice == 2)
        {
            cout << "MULTIPLAYER FRIENDS FUNCTIONS IS CURRENTLY NOT AVAILABLE";
        }

        else
        {
            cout << "Invalid Choice";
        }
    }
    else
    {
        cout << "Invalid Inputs";
    }
}

// ------------------- USER FUNCTIONS -------------------
bool userExists(const char codename[])
{
    ifstream file("players.txt");
    if (!file)
        return false;
    char u[25], p[50];
    int score;
    while (file >> u >> p >> score)
        if (strcmp(u, codename) == 0)
            return true;
    return false;
}

bool loginUser(const char codename[], const char password[])
{
    ifstream file("players.txt");
    char u[25], p[50];
    int score;
    while (file >> u >> p >> score)
        if (strcmp(u, codename) == 0 && strcmp(p, password) == 0)
            return true;
    return false;
}

void registerUser(const char codename[], const char password[])
{
    ofstream file("players.txt", ios::app);
    file << codename << " " << password << " " << "0" << endl;
    cout << "\nRegistration Successful!\n";
}

// ------------------- INSTRUCTIONS -------------------
void instrucFunc()
{
    cout << "\nINSTRUCTIONS:";
    cout << "\n- Login or register to play";
    cout << "\n- Reach the bomb 'B' before time runs out";
    cout << "\n- Use Arrow Keys or WASD to move your player 'P'\n";
}

// ------------------- LEVEL FUNCTION -------------------
void levelFunc()
{
    int levelChoice;
    cout << "\nSelect Level ";
    cout << "\n1. Easy ";
    cout << "\n2. Medium ";
    cout << "\n3. Hard \n";
    cout << "\nEnter your choice: ";
    cin >> levelChoice;

    switch (levelChoice)
    {
    case 1:
        easyGameFunc();
        break;
    case 2:
        mediumGameFunc();
        break;
    case 3:
        hardGameFunc();
        break;
    default:
        cout << "\nInvalid Choice. Returning to Menu.\n";
    }
}

// ------------------- DRAW MAP -------------------

void drawMap(int playerX, int playerY, int bombX, int bombY, int rows, int cols, int remainingTime)
{
    system("cls");

    updateBot(botX, botY, playerX, playerY, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == playerX && j == playerY)
            {
                cout << "P";
            }
            else if (i == bombX && j == bombY)
            {
                cout << "B";
            }

            else if (i == botX && j == botY)
            {
                cout << "|";
            }
            else
            {
                cout << ".";
            }
        }
        cout << endl;
    }
    cout << "\n Remaining Time: " << remainingTime << " seconds     ";
    cout << "\n Use Arrow Keys or WASD To Reach to the Bomb\n";
}

// ------------------- MOVE PLAYER -------------------
// FOR EASY
void movePlayer(int &playerX, int &playerY, int ROWS, int COLS)
{
    if (_kbhit())
    {
        char key = _getch();

        // Arrow keys
        if (key == 224)
        {
            char arrow = _getch();
            switch (arrow)
            {
            case 72:
                if (playerX > 0)
                    playerX--;
                break; // Up
            case 80:
                if (playerX < ROWS - 1)
                    playerX++;
                break; // Down
            case 75:
                if (playerY > 0)
                    playerY--;
                break; // Left
            case 77:
                if (playerY < COLS - 1)
                    playerY++;
                break; // Right
            }
        }
        else
        {
            // WASD keys
            switch (key)
            {
            case 'w':
            case 'W':
                if (playerX > 0)
                    playerX--;
                break;
            case 's':
            case 'S':
                if (playerX < ROWS - 1)
                    playerX++;
                break;
            case 'a':
            case 'A':
                if (playerY > 0)
                    playerY--;
                break;
            case 'd':
            case 'D':
                if (playerY < COLS - 1)
                    playerY++;
                break;
            }
        }
    }
}
void updateHighScore(const char codename[], int newScore)
{
    ifstream file("players.txt");
    ofstream temp("temp.txt");

    char u[25], p[50];
    int score;

    while (file >> u >> p >> score)
    {
        if (strcmp(u, codename) == 0)
        {
            if (newScore > score)
                score = newScore; // update only if higher
        }
        temp << u << " " << p << " " << score << endl;
    }

    file.close();
    temp.close();

    remove("players.txt");
    rename("temp.txt", "players.txt");
}

void showHighScore(const char codename[])
{
    ifstream file("players.txt");
    char u[25], p[50];
    int score;

    while (file >> u >> p >> score)
    {
        if (strcmp(u, codename) == 0)
        {
            cout << "Your Highest Score: " << score << endl;
            break;
        }
    }
}

void leaderBoardFunc()
{
    system("cls");
    ifstream file("players.txt");

    char u[25], p[50];
    int score;

    cout << "LEADERBOARD\n\n";

    while (file >> u >> p >> score)
    {
        cout << u << "  Score: " << score << endl;
    }

    cout << "\nPress any key to return...";
    _getch();
}

void updateBot(int &botX, int &botY, int playerX, int playerY, int rows, int cols)
{
    if (botX < playerX)
    {
        botX++;
    }

    else if (botX > playerX)
    {
        botX--;
    }

    if (botY < playerY)
    {
        botY++;
    }
    else if (botY > playerY)
    {
        botY--;
    }

    if (botX < 0)
    {
        botX = 0;
    }

    if (botX >= rows - 1)
    {
        botX = rows - 1;
    }

    if (botY < 0)
    {
        botY = 0;
    }

    if (botY >= cols - 1)
    {
        botY = cols - 1;
    }
}

bool botHitsPlayer(int playerX, int playerY)
{
    return (playerX == botX && playerY == botY);
}

// RESET GAME

void resetEasyGame()
{
    ePlayerX = 1;
    ePlayerY = 1;

    ebombX = 7;
    ebombY = 15;
}

void resetMediumGame()
{
    mPlayerX = 1;
    mPlayerY = 1;

    mbombX = 14;
    mbombY = 25;
}
void resetHardGame()
{
    hPlayerX = 1;
    hPlayerY = 1;

    hbombX = 21;
    hbombY = 35;
}