#ifndef PLAYERS_NPC_H
#define PLAYERS_NPC_H
#include "players.h"
#include <iostream>
#include <string>
#include <vector>

//abstract class
class NPC : public Players {
protected:
    std::string m_npcName;
    std::string m_npcRole;
    std::vector <Card> m_npcHand;
public:
    NPC() {
        m_npcRole = "Commoner";
    }

    ~NPC() override {
        std::cout << "\nNPC object destroyed!!!! EVIL NPC DEFEATED!!!" << std::endl;
    }

    std::string getNPCName() {return m_npcName;}
    virtual std::vector <Card> getNPCHand() {
        return m_npcHand;
    }

    std::string getNPCRole() {return m_npcRole;}
    virtual void speak()=0;
    void setNPCRole(const std::string &npcRole) {
        m_npcRole = npcRole;
    }

    void playCard(std::string cardNum, int numCards) override { //take in card num instead
        speak();
        int i = 0;
        int found = 0;
        int playedCards [numCards];

        //find index of cardNum
        while (i < m_playerHand.size()) {
            if (m_playerHand.at(i).getFace() == cardNum) {
                playedCards[found]=i;
                found++;
            }
            if (found == numCards) {
                break;
            }
            i++;
        }
        if (found < numCards) {
            std::cout << "\nYou don't have enough of that card" << std::endl;
            return;
        }
        std::cout << getNPCName() << " playing card: ";
        for (int i:playedCards) {
            std::cout << m_playerHand.at(i) << std::endl;
        }

        for (int i = numCards-1; i >= 0; i--) {
            m_playerHand.erase(m_playerHand.begin() + playedCards[i]);
        }
    }
};
#endif //PLAYERS_NPC_H
