#include <Arduino.h>
#include "rpsw.h"
#include "credentials.h"
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>
#include <AsyncTCP.h>
#include <my_wifi.h>
#include <SPIFFS.h>
#include "leds.h"


rpsw Game = rpsw();
String userInput = "";

void checkParams(AsyncWebServerRequest *request){
    if(request->hasParam("sspb")){
        userInput = request->getParam("sspb")->value();
        Game.state = Game.playing;
    }    
}

void setup() {
    
    Serial.begin(115200);
    if (!SPIFFS.begin(true)) {
        Serial.println("An Error has occurred while mounting SPIFFS");
        return;
    }
    connectAP();

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
        {
            request->send(SPIFFS, "/index.html", String(), false, processor);
            checkParams(request);        
        });
    server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request)
        {
            request->send(SPIFFS, "/style.css", "text/css");        
        });
    server.on("/jquery.js", HTTP_GET, [](AsyncWebServerRequest *request)
        {
            request->send(SPIFFS, "/jquery.js", "text/javascript");
        });
    server.begin();

    events.onConnect([](AsyncEventSourceClient *client){
        if(client->lastId()){
            Serial.printf("Client Connected!");
        }
        client->send("hello!", NULL, millis(), 1000);
    });        
    server.addHandler(&events);
    

    Game.state = Game.waitForInput;

}

void loop() {

    String botInput;
    switch(Game.state){
        case Game.playing:
        botInput = Game.chosenInput[random(0,4)];

        Serial.print("User Input: ");
        Serial.println(userInput);
        Serial.print("Bot Input: ");
        Serial.println(botInput);

        Game.checkUserWin(userInput, botInput);
        Game.checkGamePlay();
        break;
        
        case Game.waitForInput:
        break;

        case Game.endGame:
        
            events.send(String(Game.gameScore[0].score).c_str(), "won", millis());
            events.send(String(Game.gameScore[1].score).c_str(), "lost", millis());
            events.send(String(Game.gameScore[2].score).c_str(), "tied", millis());

        if(Game.gameScore[0].score >=2){
            Serial.println("Congratulations!You are the overall winner!");
        }
        else if(Game.gameScore[1].score >=2){
            Serial.println("Better Luck Next Time. Bot is the overall winner.");
        }
        Game.reset();
        Serial.println("Game Reseted");
        break;
    }
 
}


