#include "puzzle.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

// ---------------- EASY PUZZLES ----------------
Puzzle easyPuzzles[] = {
    {1, EASY, {{{3, 4, 3}, "One number is correct and well placed"}, {{5, 2, 3}, "One number is correct but wrong place"}, {{5, 4, 3}, "Two numbers are correct but wrong place"}, {{1, 9, 0}, "Nothing is correct"}}, 4, "343"}};

// ---------------- MEDIUM PUZZLES ----------------
Puzzle mediumPuzzles[] = {
    {2, MEDIUM, {{{7, 8, 1}, "One number is correct and well placed"}, {{2, 4, 1}, "One number is correct but wrong place"}, {{9, 6, 3}, "Nothing is correct"}, {{7, 3, 4}, "One number is correct but wrong place"}}, 4, "781"}};

// ---------------- HARD PUZZLES ----------------
Puzzle hardPuzzles[] = {
    {3, HARD, {{{9, 1, 6}, "One number is correct and wrong place"}, {{8, 4, 1}, "One number is correct and well placed"}, {{3, 7, 9}, "Two numbers are correct but wrong place"}, {{5, 0, 2}, "Nothing is correct"}}, 4, "841"}};

const Puzzle &getRandomPuzzle(difficulty level)
{
    static bool seeded = false;
    if (!seeded)
    {
        srand((unsigned)time(nullptr));
        seeded = true;
    }

    if (level == EASY)
    {
        int count = sizeof(easyPuzzles) / sizeof(easyPuzzles[0]);
        return easyPuzzles[rand() % count];
    }
    else if (level == MEDIUM)
    {
        int count = sizeof(mediumPuzzles) / sizeof(mediumPuzzles[0]);
        return mediumPuzzles[rand() % count];
    }
    else
    {
        int count = sizeof(hardPuzzles) / sizeof(hardPuzzles[0]);
        return hardPuzzles[rand() % count];
    }
}

bool playPuzzle(difficulty level)
{
    const Puzzle &p = getRandomPuzzle(level);

    cout << "\n--- BOMB DISARM PUZZLE ---\n";

    for (int i = 0; i < p.clueCount; i++)
    {
        cout << p.clues[i].nums[0]
             << p.clues[i].nums[1]
             << p.clues[i].nums[2]
             << " ---> " << p.clues[i].hint << endl;
    }

    char code[4];
    cout << "\nEnter Code: ";
    cin >> code;

    return strcmp(code, p.answer) == 0;
}
