#include <iostream>
#include "Round.h"
#include "DeckOfCards.h"
#include "player.h"
#include "npc.h"

Round::Round() {
    m_roundCount = 0;
    m_scoreThisRound = 0;
    m_roleThisRound = "Commoner";
    m_roundOver = false;
    m_turnOver = false;
    //m_choice = 't';
    m_cardAmount = 0;
    m_cardNum = "Two";
    m_currentTurn = 0;
    m_turnOrder = {&m_player, &m_npc1, &m_npc2, &m_npc3};
    m_currentPlayer = m_turnOrder[m_currentTurn];
}

void Round::startRound() { // Runs All the Tasks for the Start of a New Round
    m_deck.shuffleDeck();
    m_deck.Deal(m_turnOrder);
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
        std::cout << "What card value do you want to play?" << std::endl;
        std::cout << m_currentPlayer->getPlayerHand();
        std::cin >> m_cardNum;
        std::cout << "How many cards do you want to play?" << std::endl;
        std::cin >> m_cardAmount;
        m_currentPlayer->playCard();
        if (m_currentPlayer->getPlayerHand().empty()) {
            m_turnOrder.erase(m_currentPlayer);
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

void Round::tradeCards() {

}