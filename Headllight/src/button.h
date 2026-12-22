#ifndef button_h
#define button_h

#include <Arduino.h>

class Button
{
protected:
    int btnPin;
    int in_state;
    int result;
    unsigned long button_clicked_time;
    unsigned long button_released_time;

public:
    Button(int pin);
    void start();
    int check_state();
    
};

#endif