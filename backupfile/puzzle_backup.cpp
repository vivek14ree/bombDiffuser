#include "puzzle.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

Puzzle puzzles[] = {
    {1,
     {{{3, 4, 3}, "One number is correct and well placed"},
      {{5, 2, 3}, "One number is correct but wrong place"},
      {{5, 4, 3}, "Two numbers are correct but wrong place"},
      {{1, 9, 0}, "Nothing is correct"}},
     4,
     "343"}};

int TOTAL_PUZZLES = sizeof(puzzles) / sizeof(puzzles[0]);

const Puzzle &getRandomPuzzle()
{
    static bool seeded = false;
    if (!seeded)
    {
        srand(time(nullptr));
        seeded = true;
    }
    return puzzles[rand() % TOTAL_PUZZLES];
}

bool playPuzzle()
{
    const Puzzle &p = getRandomPuzzle();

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
