#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

enum GameState {
    CAMP,
    DUNGEON,
    SHOP,
    GAME_OVER
};

class Game {
    private:
    GameState currentState;
    GameState* statePtr; // Managing state via a pointer
    int gold;
    int currentScore;

    static const int SCORE_BOARD_SIZE = 5;
    int scoreBoard[SCORE_BOARD_SIZE];
    int totalGamesPlayed;

    void playCamp();
    void playDungeon();
    void playShop();
    void displayScores() const;
    void resetRun();

    public:
    //Constructor
    Game();

    // Main game loop
    void run();
};

#endif // GAME_H