#include "rpsw.h"
#include <Arduino.h>
#include "leds.h"

leds red1= leds(34);
leds red2= leds(35);
leds blue= leds(32);
leds green1= leds(33);
leds green2= leds(25);

void rpsw::allLedoff(){
    red1.turnOff(false);
    red2.turnOff(false);
    blue.turnOff(false);
    green1.turnOff(false);
    green2.turnOff(false);
}

void rpsw::displayLed(){
    if(gameScore[0].score==1){
        green1.turnOn();
    }
    else if(gameScore[0].score==2){
        green1.turnOn();
        green2.turnOn();
    }
    else if(gameScore[1].score==1){
        red1.turnOn();
    }
    else if(gameScore[1].score==2){
        red1.turnOn();
        red2.turnOn();
    }
    else if(gameScore[2].score!=0){
        blue.turnOn();
    }

}

void rpsw::reset(){
    for (int i=0; i<3; i++){
        gameScore[i].score = 0;
    }
    state = waitForInput;
    allLedoff();
}

void rpsw::checkGamePlay(){
    if(gameScore[0].score >=2 || gameScore[1].score >=2){
        state = endGame;
    }
    else{
        state = waitForInput;
    }

    Serial.print("Result");
    Serial.print(" | Won: ");
    Serial.print(gameScore[0].score);
    Serial.print(" | Lost: ");
    Serial.print(gameScore[1].score);
    Serial.print(" | Tied: ");
    Serial.println(gameScore[2].score);
    Serial.println("--------------");
    displayLed();

}

void rpsw::checkUserWin(String user, String bot){
    if(user == bot){
        //Serial.println("It is a tie!");
        gameScore[2].score += 1;
    }
    else{
        for (int i=0; i<4; i++){
            if(solution[i][0]==user){
                if(solution[i][1]==bot || solution[i][2]==bot){
                    //Serial.println("You win!");
                    gameScore[0].score += 1;
                }
                else{
                    //Serial.println("You Lose!");
                    gameScore[1].score += 1;
                }
            }
        }
    }}
    //DisplayLed();}