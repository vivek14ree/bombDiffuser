#ifndef FUNCTIONS_H
#define FUNCTIONS_H

void gameIntro();
void menuFunc();
void instrucFunc();
void safetyInfo();
void leaderBoardFunc();

void stgameFunc();
void playerTypeFunc();
void levelFunc();

void easyGameFunc();
void mediumGameFunc();
void hardGameFunc();

bool userExists(const char codename[]);
bool loginUser(const char codename[], const char password[]);
void registerUser(const char codename[], const char password[]);
void updateHighScore(const char codename[], int newScore);
void showHighScore(const char codename[]);

void drawMap(int playerX, int playerY,
             int bombX, int bombY,
             int rows, int cols,
             int remainingTime);

void movePlayer(int &playerX, int &playerY, int ROWS, int COLS);

void updateBot(int &botX, int &botY, int playerX, int playerY, int rows, int cols);
bool botHitsPlayer(int playerX, int playerY);

#endif
