
#ifndef PLAYERS_BABYNPC3_H
#define PLAYERS_BABYNPC3_H
#include "npc.h"
#include <random>
#include <vector>
#include <iostream>

class BabyNPC3 : public NPC {
    std::string m_babynpc3Name = "Palace Boss"; //bosses

public:
    BabyNPC3() {
        std::vector<std::string> namesList={"Kamoshida","Madarame","Kaneshiro","Wakaba","Okumura","Sae","Shido","Maruki"};
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, namesList.size() - 1);
        m_playerName = namesList[dis(gen)];
    }
    void speak() override {
        std::vector<std::string> lines = {"I make the rules here.", "You can't stop me!", "Shut up!", "You're going to lose. I'll make sure of it", "You can't win. It's impossible!", "No one can beat me!", "Drop dead!", "You can't escape me!"};
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, lines.size() - 1);
        int index = dis(gen);
        std::cout << lines[index] << std::endl;
    }
};

#endif //PLAYERS_BABYNPC3_H
