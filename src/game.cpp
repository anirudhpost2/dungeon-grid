#include "../include/game.h"

Game::Game() {
    std::srand(std::time(0));
    totalGamesPlayed = 0;
    for (int i = 0; i < SCORE_BOARD_SIZE; ++i) {
        scoreBoard[i] = 0;
    }
}

void Game::resetRun() {
    gold = 10;
    currentScore = 0;
    currentState = CAMP;
    statePtr = &currentState; // Pointing to the current state variable
}

void Game::run() {
    std::cout << "===================================\n";
    std::cout << "   WELCOME TO THE DUNGEON GRID!    \n";   
    std::cout << "===================================\n";

    bool quit = false;
    while (!quit) {
        resetRun();
        std::cout << "\n--- Starting a New Run! ---\n";

        // Execution routes based on the state pointer dereference
        while (*statePtr != GAME_OVER) {
            switch (*statePtr) {
                case CAMP:    playCamp(); break;
                case DUNGEON: playDungeon(); break;
                case SHOP:    playShop(); break;
                default:      *statePtr = GAME_OVER; break;
            }
        }

        std::cout << "\nRun over! You finished with a score of: " << currentScore << "\n";

        // Store score in our fixed array (wraps around via modulo)
        scoreBoard[totalGamesPlayed % SCORE_BOARD_SIZE] = currentScore;
        totalGamesPlayed++;

        displayScores();

        std::cout << "\nDo you want to start a completely new run? (y/n): ";
        char choice;
        std::cin >> choice;
        if (choice == 'n' || choice == 'N') {
            quit = true;
        }
    }

std::cout << "\nThanks for playing! Final High Scores:\n";
displayScores();

}  

void Game::playCamp() {
    std::cout << "\n[CAMP] You are resting safely. Gold: " << gold << "\n";
    std::cout << "1. Enter the Dungeon\n2. Visit the Shop\n3. Retire (End Run)\nChoose: ";
    int choice;
    std::cin >> choice;

    if (choice == 1)      *statePtr = DUNGEON; // Mutating state through pointer
    else if (choice == 2) *statePtr = SHOP;
    else                  *statePtr = GAME_OVER;
}

void Game::playDungeon() {
    std::cout << "\n[DUNGEON] You delve into the dark rooms...\n";
    int event = std::rand() % 3;

    if (event == 0) {
        std::cout << "-> You found a treasure chest! (+20 Gold, +50 Score)\n";
        gold += 20;
        currentScore += 50;
        *statePtr = CAMP;
    } else if (event == 1) {
        std::cout << "-> You fought a goblin and won! (+5 Gold, +30 Score)\n";
        gold += 5;
        currentScore += 30;
        *statePtr = CAMP;
    } else {
        std::cout << "-> Ambushed by a Dragon! You barely escaped with your life. (-10 Gold)\n";
        gold -= 10;
        if (gold < 0) gold = 0;
        *statePtr = GAME_OVER;
    }
}

void Game::playShop() {
    std::cout << "\n[SHOP] Welcome to the merchant bazaar! Gold: " << gold << "\n";
    std::cout << "1. Buy Mystery Charm (Costs 15 Gold)\n2. Return to Camp\nChoose: ";
    int choice;
    std::cin >> choice;

    if (choice == 1) {
        if (gold >= 15) {
            gold -= 15;
            std::cout << "-> You bought the charm! You feel lucky.\n";
        } else {
            std::cout << "-> You don't have enough gold!\n";
        }
    }
    *statePtr = CAMP; 
}

void Game::displayScores() const {
    std::cout << "=== SCORE HISTORY ===\n";
    for (int i = 0; i < SCORE_BOARD_SIZE; ++i) {
        std::cout << "Slot [" << i + 1 << "]: " << scoreBoard[i] << "\n";
    }
    std::cout << "=====================\n";
}