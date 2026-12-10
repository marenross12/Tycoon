
#ifndef PLAYERS_BABYNPC1_H
#define PLAYERS_BABYNPC1_H
#include "npc.h"
#include <vector>
#include <string>
#include <random>

class BabyNPC1 : public NPC {
private:
    std::string m_babynpc1Name="Phantom Thief"; //playable characters
    std::string m_line;
    std::vector<std::string> lines = {"Showtime", "Not Bad. My turn.", "Dammit Seriously?!", "Nothing too crazy, okay?", "Could be worse.", "Take your best shot!", "I'll show you!", "I'M bankrupt?!", "Are you kidding me right now?", "I'm not going to let you win!"};
public:
    BabyNPC1() {
        std::vector<std::string> namesList={"Ryuji","Anne","Yusuke","Kasumi","Akechi","Makoto","Futaba","Haru","Morgana"};
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, namesList.size() - 1);
        m_playerName = namesList[dis(gen)];
    }
    void speak() override {
        //set line to a random element from lines
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, lines.size() - 1);
        m_line = lines[dis(gen)];
        std::cout << "\n"<<m_line << std::endl;

    }
};

#endif //PLAYERS_BABYNPC1_H
