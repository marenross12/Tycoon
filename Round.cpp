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
    m_cardNum = "";
    m_numOfCards = 0;
    m_currentTurn = 0;
    m_turnOrder = {&m_player, &m_npc1, &m_npc2, &m_npc3};
    m_currentPlayer = m_turnOrder[m_currentTurn];
    m_passCount = 0;
    m_lastPlayerToPlay = nullptr;
    m_handWinnerStillInRound = false;
    m_isJoker = false;
    m_playAgain = false;
    m_3OfSpadesPlayed = false;
    m_8StopPlayed = false;
    m_revolutionPlayed = false;
    m_matchingCount = 0;
}

void Round::startRound() { // Runs All the Tasks for the Start of a New Round
    m_roundCount++;
    m_deck.shuffleDeck();
    m_deck.Deal(m_player, m_npc1, m_npc2, m_npc3);
    if (m_roundCount == 1) { // Check if it's the First Round to Assign the Role Commoner and Turn Order Based on the 2 Of Hearts
        m_roleThisRound = "Commoner";
        checkFor2OfHearts();
    }
    if (m_roundCount >= 2) { // Check if it's Beyond the First Round to Trade Cards and Assign Turn Order Based on Roles
        //checkForBeggar();
        //tradeCards();
    }
    while (!m_roundOver) {
        resetTurnOver(); // Starts a new turn
        m_currentPlayer = m_turnOrder[m_currentTurn]; // Assigns the current player
        takeTurn(); // Takes turn for the current player

        // Used to check if a player is out of cards and takes them out of the turn order vector
        if (m_currentPlayer->getPlayerHand().empty()) {
            m_playAgain = false; // Gets rid of extra turn if they have no cards left
            std::cout << m_currentPlayer->getPlayerName() << " is out of cards!" << std::endl;
            m_turnOrder.erase(m_turnOrder.begin() + m_currentTurn);

            // Used to check if there's one player left with cards, and if so, ends the round
            if (m_turnOrder.size() <= 1) {
                m_roundOver = true;
                break;
            }

            // A way to keep m_currentTurn in the bounds of the vector if the player that got out is the last player in the turn order
            if (m_currentTurn >= m_turnOrder.size()) {
                m_currentTurn = 0;
            }
        }
        // Resets m_playAgain so players only get one extra turn if they met a requirement
        else if (m_playAgain) {
            m_playAgain = false;
        }
        // Used to check if 3 players have passed in a row and resets the card chain to let the player who played last play again
        else if (m_lastPlayerToPlay != nullptr && m_passCount >= static_cast<int>(m_turnOrder.size()) - 1) {
            std::cout << m_lastPlayerToPlay->getPlayerName() << " won the hand! They start the next card chain!" << std::endl;
            resetCardChain();
            m_passCount = 0;
            m_handWinnerStillInRound = false;

            // Finds the player's index who won the hand and sets them as the current player
            for (int i = 0; i < static_cast<int>(m_turnOrder.size()); i++) {
                if (m_turnOrder[i] == m_lastPlayerToPlay) {
                    m_currentTurn = i;
                    m_handWinnerStillInRound = true;
                    break;
                }
            }
            // Advances the turn if the player who won the hand has no cards left in hand
            if (!m_handWinnerStillInRound) {
                m_currentTurn = (m_currentTurn + 1) % static_cast<int>(m_turnOrder.size());
            }
        }
        else {
            // Advance to the next player as normal if no one is out of cards
            m_currentTurn = (m_currentTurn + 1) % static_cast<int>(m_turnOrder.size());
        }
    }
}

std::ostream& operator<<(std::ostream &os, Players* player) {
    std::vector<Card> hand = player->getPlayerHand();
    for (size_t i = 0; i < hand.size(); i++) {
        if (i % 2 == 0) {
            os << std::endl;
        }
        os << hand[i] << ", ";
    }
    os << std::endl;
    return os;
}

void Round::takeTurn() {
    std::cout << m_currentPlayer->getPlayerName() << "! Your Turn! You are a " << m_player.getRole() << "!" << std::endl;
    std::cout << "Cards Left in Hand: " << m_currentPlayer->getPlayerHand().size() << std::endl;
    while (!m_turnOver) {
        std::cout << "Do you want to play any cards (C)? If you can't play any, you may pass (P)." << std::endl;
        std::cout << m_currentPlayer;
        std::cin >> m_choice;
        if (m_choice == 'c'|| m_choice == 'C') {
            std::cout << "What face value do you want to play?" << std::endl;
            std::cin >> m_cardNum;
            std::cout << "How many of that face value do you want to play?" << std::endl;
            std::cin >> m_numOfCards;
            std::cout << "Do you want to select another card? Y/N" << std::endl;
            std::cin >> m_choice;
            while (m_choice == 'Y' || m_choice == 'y') {
                std::cout << "What face value do you want to play?" << std::endl;
                std::cin >> m_cardNum;
                std::cout << "How many of that face value do you want to play?" << std::endl;
                std::cin >> m_numOfCards;
                std::cout << "Do you want to select another card? Y/N" << std::endl;
                std::cin >> m_choice;
            }
            if (m_choice == 'n' || m_choice == 'N') {
                checkFor3OfSpades();
                checkFor8Stop();
                checkForRevolution();
                m_currentPlayer->playCard(m_cardNum, m_numOfCards);
                m_passCount = 0; // Resets the pass counter
                m_lastPlayerToPlay = m_currentPlayer; // Assigns the current player as the last player who played
                m_turnOver = true;
            }
        }
        if (m_choice == 'P' || m_choice == 'p') {
            std::cout << m_currentPlayer->getPlayerName() << " passed!" << std::endl;
            m_passCount++; // Adds 1 to the pass counter for each pass
            m_turnOver = true;
        }
    }
}

int Round::getScoreThisRound() const {
    return m_scoreThisRound;
}

void Round::resetTurnOver() {
    m_turnOver = false;
}

void Round::resetRoundOver() {
    m_roundOver = false;
}

int Round::getRoundCount() const {
    return m_roundCount;
}

void Round::resetCardChain() {
    m_isJoker = false;
}

void Round::checkFor3OfSpades() {
    m_3OfSpadesPlayed = false;

    // Checks to see if the card chosen is a 3 of Spades
    if (m_cardNum == "3" && m_numOfCards == 1) {
        for (Card& card : m_currentPlayer->getPlayerHand()) {
            if (card.getFace() == "3" && card.getSuit() == "Spades") {
                m_3OfSpadesPlayed = true;
                break;
            }
        }
    }
    // Checks to see if the 3 of Spades was played to beat a Joker Card
    if (m_isJoker && m_3OfSpadesPlayed) {
        std::cout << m_currentPlayer->getPlayerName() << " beat the Joker Card with a 3 of Spades! They play again!" << std::endl;
        resetCardChain();
        m_isJoker = false;
        m_playAgain = true;
    }
    else {
        // Keeps track of whether or not a newly played card is the Joker
        m_isJoker = (m_cardNum == "Joker");
    }
}

void Round::checkFor8Stop() {
    m_8StopPlayed = false;

    // Checks to see if the card is an 8 of any face
    if (m_cardNum == "8") {
        for (Card& card : m_currentPlayer->getPlayerHand()) {
            if (card.getFace() == "8") {
                m_8StopPlayed = true;
                break;
            }
        }
    }

    // Checks to see if an 8 stop was played to skip everyone else
    if (m_8StopPlayed) {
        std::cout << m_currentPlayer->getPlayerName() << " played an 8-Stop! They skip everyone else and goes again!" << std::endl;
        resetCardChain();
        m_playAgain = true;
    }
}

void Round::checkForRevolution() {
    m_revolutionPlayed = false;

    // Checks to see if the number of cards is four
    if (m_numOfCards == 4) {
        for (Card& card : m_currentPlayer->getPlayerHand()) {
            if (card.getFace() == m_cardNum || card.getFace() == "Joker") {
                m_matchingCount++;
            }
        }
        if (m_matchingCount >= 4) {
            m_revolutionPlayed = true;
        }
    }

    // Checks to see if a Revolution was played to reverse the card strength
    if (m_revolutionPlayed) {
        m_deck.Reversal4();
        std::cout << m_currentPlayer->getPlayerName() << " played a Revolution! The card strength is now reversed and they go again!" << std::endl;
        resetCardChain();
        m_playAgain = true;
    }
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

/*void Round::checkForBeggar() {
    for (int i = 0; i < m_turnOrder.size(); i++) {
        for () {
            if () {
                m_currentTurn = i;
                m_currentPlayer = m_turnOrder[m_currentTurn];
                std::cout << m_turnOrder[i]->getRole();
                return;
            }
        }
    }
}*/

void Round::tradeCards() {
    if (m_currentPlayer->getRole() == "Tycoon") {
        std::cout << "You are the Tycoon! You trade your two weakest cards with the Beggar!" << std::endl;
        std::cout << m_currentPlayer;

    }
    if (m_currentPlayer->getRole() == "Rich") {
        std::cout << "You are the Rich! You trade your weakest card with the Poor!" << std::endl;
        std::cout << m_currentPlayer;

    }
    if (m_currentPlayer->getRole() == "Poor") {
        std::cout << "You are the Poor! You trade your strongest card with the Rich!" << std::endl;
        std::cout << m_currentPlayer;

    }
    if (m_currentPlayer->getRole() == "Beggar") {
        std::cout << "You are the Beggar! You trade your two strongest cards with the Tycoon!" << std::endl;
        std::cout << m_currentPlayer;

    }
}