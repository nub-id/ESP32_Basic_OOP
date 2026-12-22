#include "leds.h"
#include <Arduino.h>

leds::leds(int pin){
    LedPin = pin;
    pinMode(LedPin, OUTPUT);
}

void leds::turnOn(){
    digitalWrite(LedPin, HIGH);
}

void leds::turnOff(bool analogOff){
    if(analogOff){
        analogWrite(LedPin, 0);
    } else {
        digitalWrite(LedPin, LOW);
    }
}

void leds::toggle(){
    digitalWrite(LedPin, !digitalRead(LedPin));
}

void leds::turnOffAfterDelay(int milliseconds, bool analogOff){
    unsigned long currentMillis = millis();
    if (!digitalRead(LedPin)){
        digitalWrite(LedPin, HIGH);
    }
    if (currentMillis - prevMillisTurnOff <= milliseconds){

    } else {
        turnOff(analogOff);
    }
}

void leds::fadeOn(int milliseconds){
    unsigned long currentMillis = millis();
    if (currentMillis - prevMillisFadeOn >= milliseconds){
        prevMillisFadeOn = currentMillis;
        if (brightness <= 255){
            analogWrite(LedPin, brightness);
            brightness += fadeAmount;
        }
        else if (brightness > 255){
            brightness = 0;
        }
    }
}

void leds::pulsate(int delay_ms){
    unsigned long currentMillis = millis();
    if (pulsateMode == 1){
        if (currentMillis - prevMillisPulsate >= delay_ms){
            prevMillisPulsate = currentMillis;
            analogWrite(LedPin, brightness);
            brightness += fadeAmount;
            if (brightness <= 0 || brightness >= 255){
                fadeAmount = -fadeAmount;
            }
        }
    }
}

void leds::setPulsateMode(bool val){
    if (val){
        pulsateMode = 1;
    } else {
        pulsateMode = 0;
    }
}

void leds::flash(int delay_ms){
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= delay_ms){
        previousMillis = currentMillis;
        toggle();
    }
}