
#ifndef PLAYERS_PLAYERS_H
#define PLAYERS_PLAYERS_H
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include "Card.h"

class Players {
protected:
    std::string m_playerName;
    std::string m_playerRole;

    std::vector <Card>m_playerHand;
public:
    Players() {
        m_playerRole = "Commoner";
        m_playerName = "Joker";
    }

    virtual ~Players() {
        std::cout << "\nPlayer object destroyed!!! MWWHAHAHAHAHAHA" << std::endl;
    }
    std::string getPlayerName() {
        return m_playerName;
    }

    std::vector<Card> &getPlayerHand() {
        /*for (int i = 0; i < m_playerHand.size(); i++) {
            if (i % 2 == 0) {
                std::cout<<std::endl;
            }
            std::cout << m_playerHand[i] << ", ";
        }
        std::cout << std::endl;*/
        return m_playerHand;
    }
    virtual void playCard(std::string cardNum, int numCards) { //take in card num instead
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
        std::cout << getPlayerName() << " playing card: ";
        for (int i:playedCards) {
            std::cout << m_playerHand.at(i) << std::endl;
        }

        for (int i = numCards-1; i >= 0; i--) {
            m_playerHand.erase(m_playerHand.begin() + playedCards[i]);
        }
    }
    void setRole(const std::string &role) {
        m_playerRole = role;
    }
    std::string getRole() {
        return m_playerRole;
    }
    void fillHand(const Card &a) {
        m_playerHand.push_back(a);
    }
    void clearHand() {
        m_playerHand.clear();
    }
    void sortHand() { // sorts cards by card strength in hand
        std::sort(m_playerHand.begin(), m_playerHand.end(),
            [](Card &a, Card &b) {
                auto rankKey = [](Card &c) {
                    if (c.getFace() == "Joker") {
                        return 1000;
                    }
                    int s = c.getStrengthValue();
                    return Card::m_isReversed ? -s : s;
                };
                int ka = rankKey(a);
                int kb = rankKey(b);
                if (ka != kb) {
                    return ka < kb;
                }
                return a.getSuit() < b.getSuit();
            });
    }
};



#endif //PLAYERS_PLAYERS_H
