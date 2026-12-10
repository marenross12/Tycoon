#include "StartingMenu.h"

#include <iostream>
#include <ostream>
#include "TycoonGame.h"

StartingMenu::StartingMenu() {
    m_gameTitle = "THIEVES DEN TYCOON!";
    m_menuChoice = 0;
    m_gameDifficulty = 't';
}

void StartingMenu::displayGameTitle() const { // Displays the Game Title
    std::cout << m_gameTitle << std::endl << std::endl;
}

void StartingMenu::displayMenuOptions() { // Displays the Main Menu and Allows a Choice
    std::cout << "Pick an Option:" << std::endl;
    std::cout << "---------------" << std::endl;
    std::cout << "1. Play Game\n"
    << "2. Read Rules\n"
    << "3. Select Difficulty\n" << std::endl;
}

void StartingMenu::selectMenuOption() {
    while (m_menuChoice != 1) {
        displayMenuOptions();
        std::cin >> m_menuChoice;
        if (m_menuChoice == 1) { // Option to Play the Game
            std::system("cls");
            m_tycoon.playGame();
        }
        else if (m_menuChoice == 2) { // Option to Read the Rules
            std::system("cls");
            TycoonGame::displayTycoonRules();
            std::cout << "\nType 0 to Return to Main Menu: ";
            std::cin >> m_menuChoice;

                std::system("cls");

        }
        else if (m_menuChoice == 3) { // Option to Set the Difficulty
            std::system("cls");
            std::cout << "Choose a Difficulty:" << std::endl;
            std::cout << "--------------------" << std::endl;
            std::cout << "Easy (e)\n"
            << "Medium (m)\n"
            << "Hard (h)\n" << std::endl;
            std::cin >> m_gameDifficulty;
            std::system("cls");
        }
    }
}
