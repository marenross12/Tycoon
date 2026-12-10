#include <iostream>
#include "Round.h"
#include "DeckOfCards.h"
#include "players.h"
#include "npc.h"

Round::Round() {
    m_roundCount = 0;
    m_scoreThisRound = 0;
    m_roleThisRound = "Commoner";
    m_roundOver = false;
    m_turnOver = false;
    m_choice = 't';
    m_cardIndex = 0;
    //m_cardNum = "Two";
    m_currentTurn = 0;
    m_turnOrder = {&m_player, &*m_npc1, &*m_npc2, &*m_npc3};
    m_currentPlayer = m_turnOrder[m_currentTurn];
}

void Round::startRound() { // Runs All the Tasks for the Start of a New Round
    m_deck.shuffleDeck();
    m_deck.Deal(m_player, *m_npc1, *m_npc2, *m_npc3);
    if (m_roundCount == 1) { // Check if it's the First Round to Assign the Role Commoner and Turn Order Based on the 2 Of Hearts
        m_roleThisRound = "Commoner";
        checkFor2OfHearts();
    }
    if (m_roundCount >= 2) { // Check if it's Beyond the First Round to Trade Cards and Assign Turn Order Based on Roles
        tradeCards();
    }
}

std::ostream operator<<(const std::ostream & lhs, const std::vector<Card> & rhs);

void Round::takeTurn() {
    std::cout << m_currentPlayer->getPlayerName() << "! Your Turn! You are a " << m_player.getRole() << "!" << std::endl;
    std::cout << "Cards Left in Hand: " << m_currentPlayer->getPlayerHand().size() << std::endl;
    while (!m_turnOver) {
        std::cout << "What card(s) do you want to play (C)? If you can't play any, you may pass (P)." << std::endl;
        std::cout << m_currentPlayer->getPlayerHand().at(0);
        std::cin >> m_choice;
        if (m_choice == 'c'|| m_choice == 'C') {
            std::cin >> m_cardIndex;
            std::cout << "Do you want to select another card? Y/N" << std::endl;
            std::cin >> m_choice;
            while (m_choice == 'Y' || m_choice == 'y') {
                std::cout << "What card(s) do you want to play?" << std::endl;
                std::cin >> m_cardIndex;
                std::cout << "Do you want to select another card? Y/N" << std::endl;
                std::cin >> m_choice;
            }
            if (m_choice == 'n' || m_choice == 'N') {
                m_currentPlayer->playCard(m_cardIndex);
                m_turnOver = true;
            }
        }
        if (m_choice == 'P' || m_choice == 'p') {
            m_turnOver = true;
        }
        if (m_currentPlayer->getPlayerHand().empty()) {
            //m_turnOrder.erase(m_currentPlayer);
        }
    }
}

int Round::getScoreThisRound() const {
    return m_scoreThisRound;
}

void Round::resetRoundOver() {
    m_roundOver = false;
}

int Round::getRoundCount() const {
    return m_roundCount;
}

void Round::resetCardChain() {

}

void Round::checkForRevolution() {

    resetCardChain();
}

void Round::checkFor2OfHearts() { // Function to Check for the 2 Of Hearts to Determine Who is Going First
    for (int i = 0; i < m_turnOrder.size(); i++) {
        for (Card card : m_turnOrder[i]->getPlayerHand()) {
            if (card.get2Hearts()) {
                m_currentTurn = i;
                m_currentPlayer = m_turnOrder[m_currentTurn];
                std::cout << m_turnOrder[i]->getPlayerName() << " has the 2 of Hearts! You go first!" << std::endl;
                return;
            }
        }
    }
}

void Round::checkForTycoon() {
 /*   for (int i = 0; i < m_turnOrder.size(); i++) {
        for () {
            if () {
                m_currentTurn = i;
                m_currentPlayer = m_turnOrder[m_currentTurn];
                std::cout << m_turnOrder[i]->getRole();
                return;
            }
        }
    }*/
}

void Round::tradeCards() {
    if (m_currentPlayer->getRole() == "Tycoon") {
        std::cout << "You are the Tycoon! You trade your two weakest cards with the Beggar!" << std::endl;
        std::cout << m_currentPlayer->getPlayerHand().at(0);

    }
    if (m_currentPlayer->getRole() == "Rich") {
        std::cout << "You are the Rich! You trade your weakest card with the Poor!" << std::endl;
        std::cout << m_currentPlayer->getPlayerHand().at(0);

    }
    if (m_currentPlayer->getRole() == "Poor") {
        std::cout << "You are the Poor! You trade your strongest card with the Rich!" << std::endl;
        std::cout << m_currentPlayer->getPlayerHand().at(0);

    }
    if (m_currentPlayer->getRole() == "Beggar") {
        std::cout << "You are the Beggar! You trade your two strongest cards with the Tycoon!" << std::endl;
        std::cout << m_currentPlayer->getPlayerHand().at(0);

    }
}
std::string Round::fix(std::string s) {
    std::string t;
    t.push_back(static_cast<char>(toupper(s.at(0))));
    for (int i=1;i<s.size();i++) {
        t.push_back(static_cast<char>(std::tolower(s.at(i))));
    }
    return t;
}