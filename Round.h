//
// Created by awalt on 11/17/2026.
//

#ifndef TYCOON_ROUND_H
#define TYCOON_ROUND_H
#include <string>
#include "DeckOfCards.h"
#include "players.h"
#include "babynpc1.h"
#include "babynpc2.h"
#include "babynpc3.h"

class Round {
private:
    DeckOfCards m_deck;
    Card m_card;
    Players m_player;
    BabyNPC1 m_npc1;
    BabyNPC2 m_npc2;
    BabyNPC3 m_npc3;
    int m_roundCount;
    int m_scoreThisRound;
    std::string m_roleThisRound;
    bool m_roundOver;
    bool m_turnOver;
    char m_choice;
    std::string m_cardNum;
    int m_numOfCards;
    int m_currentTurn;
    Players *m_currentPlayer;
    std::vector<Players*> m_turnOrder;
    int m_passCount;
    Players* m_lastPlayerToPlay;
    bool m_handWinnerStillInRound;
    bool m_isJoker;
    bool m_playAgain;
    bool m_3OfSpadesPlayed;
    bool m_8StopPlayed;
    bool m_revolutionPlayed;
    int m_matchingCount;
public:
    Round();
    void startRound();
    void takeTurn();
    int getScoreThisRound() const;
    void resetTurnOver();
    void resetRoundOver();
    int getRoundCount() const;
    void resetCardChain();
    void checkFor3OfSpades();
    void checkFor8Stop();
    void checkForRevolution();
    void checkFor2OfHearts();
    void checkForBeggar();
    void tradeCards();

    friend std::ostream& operator<<(std::ostream &os, Players* player);
};


#endif //TYCOON_ROUND_H
