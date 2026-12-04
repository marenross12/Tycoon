//
// Created by awalt on 11/17/2026.
//

#ifndef TYCOON_ROUND_H
#define TYCOON_ROUND_H
#include <string>
#include "DeckOfCards.h"
#include "players.h"
#include "babynpc1.h"
#include <memory>
#include "Demo.h"

class Round {
private:
    DeckOfCards m_deck;
    Card m_card;
    Players m_player;
    std::unique_ptr<NPC> m_npc1;
    std::unique_ptr<NPC> m_npc2;
    std::unique_ptr<NPC> m_npc3;
    int m_roundCount;
    int m_scoreThisRound;
    std::string m_roleThisRound;
    bool m_roundOver;
    bool m_turnOver;
    char m_choice;
    int m_cardIndex;
    int m_currentTurn;
    Players *m_currentPlayer;
    std::vector<Players*> m_turnOrder;
public:
    Round();
    void startRound();
    void takeTurn();
    int getScoreThisRound() const;
    void resetRoundOver();
    int getRoundCount() const;
    void resetCardChain();
    void checkForRevolution();
    void checkFor2OfHearts();
    void checkForTycoon();
    void tradeCards();
    std::string fix(std::string s);
};


#endif //TYCOON_ROUND_H
