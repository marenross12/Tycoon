
#ifndef PLAYERS_BABYNPC2_H
#define PLAYERS_BABYNPC2_H
#include "npc.h"
#include <random>

class BabyNPC2 : public NPC {
    std::string m_babynpc2Name = "Random Stranger"; //confidants

public:
    BabyNPC2() {
        std::vector<std::string> namesList={"Mifune","Minehisa","Takemi","Sadayo","Ichiko","Shinya","Hifumi","Mishima","Yoshida","Niijima","Takuto"};
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, namesList.size() - 1);
        m_playerName = namesList[dis(gen)];
    }
    void speak() override {
        std::vector<std::string> lines = {"Uh, what the hell?", "How rude. I'll show you.", "Having fun yet?", "I can be your ally. You have to trust me","We're both just doing our best aren't we?", "Please calm down", "Don't get so worked up.","This game is rigged!", "Bring it on, lady!!"};
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, lines.size() - 1);
        int index = dis(gen);
        std::cout << lines[index] << std::endl;

    }

};

#endif //PLAYERS_BABYNPC2_H
