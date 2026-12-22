#ifndef rpsw_h
#define rpsw_h

#include <Arduino.h>

class rpsw
{
    private:
        String solution[4][3] = {
            {"scissors", "paper", ""},
            {"stone", "scissors", ""},
            {"paper", "stone", "wells"},
            {"wells", "scissors", "stone"}};
        struct scores
        {
            String match;
            int score;
        };
        int previusScore;

    public:
        enum states
        {
            playing,
            waitForInput,
            endGame
        } state;
        String chosenInput[4] = {
            "scissors",
            "stone",
            "paper",
            "wells"};
        scores gameScore[3] = {
            {"won", 0},
            {"lost", 0},
            {"draw", 0}};
        void allLedoff();
        void displayLed();
        void checkGamePlay();
        void checkUserWin(String userInput, String botInput);
        void reset();
};

#endif