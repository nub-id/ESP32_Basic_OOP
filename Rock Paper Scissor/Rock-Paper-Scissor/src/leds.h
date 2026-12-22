#ifndef leds_h
#define leds_h

#include <Arduino.h>

class leds{    
    private:
        int LedPin;
        int brightness = 0;
        int fadeAmount = 5;
        int pulsateMode = 1;

        unsigned long previousMillis = 0;
        unsigned long prevMillisTurnOff = 0;
        unsigned long prevMillisPulsate = 0;
        unsigned long prevMillisFadeOn = 0;
        unsigned long prevMillisFadeoff = 0;

    public:
        leds(int pin);
        void turnOn();
        void turnOff(bool analogOff);
        void fadeOn(int milliseconds);
        void toggle();
        void flash(int delay_ms);
        void turnOffAfterDelay(int milliseconds, bool analogOff);
        void pulsate(int delay_ms);
        void setPulsateMode(bool val);
};


#endif