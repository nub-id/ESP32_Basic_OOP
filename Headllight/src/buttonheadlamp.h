#ifndef buttonheadlamp_h
#define buttonheadlamp_h

#include "button.h"
#include <Arduino.h>

class ButtonHeadLamp : public Button{
    public:
        using Button::Button;
        void check_fade();

};

#endif