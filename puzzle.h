#ifndef PUZZLE_H
#define PUZZLE_H

enum difficulty
{
    EASY,
    MEDIUM,
    HARD
};

struct Clue
{
    int nums[3];
    const char *hint;
};

struct Puzzle
{
    int id;
    difficulty level;
    Clue clues[5];
    int clueCount;
    const char *answer;
};

const Puzzle &getRandomPuzzle(difficulty level);
bool playPuzzle(difficulty level);

void resetEasyGame();
void resetMediumGame();
void resetHardGame();
#endif