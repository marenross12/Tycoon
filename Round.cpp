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
    m_choice = 't';
    m_currentTurn = 0;
    m_turnOrder = {&m_player, &m_npc1, &m_npc2, &m_npc3};
    m_currentPlayer = m_turnOrder[m_currentTurn];
}

void Round::startRound() {
    m_deck.shuffleDeck();
    m_deck.Deal();
    if (m_roundCount == 1) {
        m_roleThisRound = "Commoner";
        checkFor2OfHearts();
    }
    if (m_roundCount >= 2) {
        tradeCards();
    }
}

void Round::takeTurn() {
    std::cout << m_currentPlayer->getPlayerName() << "! Your Turn! You are a " << m_player.getRole() << "!" << std::endl;
    std::cout << "Cards Left in Hand: " << m_player.getPlayerHand().size() << std::endl;
    while (!m_turnOver) {
        std::cout << "What card(s) do you want to play?" << std::endl;
        std::cin >> m_choice;
    }
}

int Round::getScoreThisRound() const {
    return m_scoreThisRound;
}

void Round::resetRoundOver() {

}

int Round::getRoundCount() const {
    return m_roundCount;
}

void Round::resetCardChain() {

}

void Round::checkForRevolution() {

}

void Round::checkFor2OfHearts() {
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