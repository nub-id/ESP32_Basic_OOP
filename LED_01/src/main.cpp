#include <Arduino.h>
#include "leds.h"
unsigned long prevMillis = 0;

const int numLeds = 8;

leds red1(13);

leds ledArray[numLeds]={
    leds(13),
    leds(14),
    leds(26),
    leds(33),
    leds(12),
    leds(27),
    leds(25),
    leds(32)
};

void pulseAll(){
    for(int i =0; i < numLeds; i++){
        ledArray[i].pulsate(10);
        
    }
}
void flashAll(int delay_ms){
    for(int i =0; i < numLeds; i++){
        ledArray[i].flash(delay_ms);
        
    }
}

void flashOnebyOne(int delay_ms){
    unsigned long currentMillis = millis();
    if (currentMillis - prevMillis >= delay_ms){
        prevMillis = currentMillis;
        static int index = 0;
        ledArray[index].toggle();
        index++;
        if (index >= numLeds){
            index = 0;
        }
    }
}

void setup() {
    // Initialize serial communication at 9600 baud rate
    Serial.begin(9600);
    
    
    // Set pin 9 as an output pin
    //red1.turnOn();
    //green1.turnOn();
    //blue1.turnOn();
    //white1.turnOn();

}

void loop() {
   delay(1000);
   red1.turnOff(false);

}

