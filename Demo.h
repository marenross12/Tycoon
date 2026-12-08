//
// Created by Mishael Garrett on 12/1/26.
//

#ifndef TYCOON_DEMO_H
#define TYCOON_DEMO_H
#include "npc.h"
#include <vector>
#include <string>
#include <random>
class Demo: public NPC {
private:
    std::string m_line;
    std::string m_npcName = "Yami Yugi";
    std::vector<std::string> lines = {"It's time to DUEL!", "I play ", " in attack position!", "Impossible!", "How could I have lost?"};
public:
    void speak() override {
        //set line to a random element from lines
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, lines.size() - 1);
        m_line = lines[dis(gen)];
        std::cout << m_line << std::endl;
    }
    void speak(int word){
        //outpring specific line unless out of bounds
       if (word<lines.size()&&word>=0) {
           std::cout<<lines.at(word);
       }
        else std::cout<<"DShIgyuGyuGRDTsRYKf";
    }
    void play(std::vector<Card> used) {
        speak(1);
        for (int i=0; i<used.size();i++) {
            if (i<used.size()-1) {
                std::cout<<used.at(i)<<", ";
            }
            else {
                std::cout<<"and "<<used.at(i);
            }

        }
        speak(2);
        std::cout<<std::endl;
    }
    ~Demo() override {
        std::cout << "Atem object destroyed!!!" << std::endl;
    }
    /*std::vector<Card> getNPCHand() override {
        return m_npcHand;
    }*/
};


#endif //TYCOON_DEMO_H
