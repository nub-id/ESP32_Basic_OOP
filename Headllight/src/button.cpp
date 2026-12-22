#include <Arduino.h>
#include "button.h"

Button::Button(int pin){
    btnPin = pin;
}

void Button::start(){
    pinMode(btnPin, INPUT_PULLUP);
    in_state = HIGH;
}

int Button::check_state(){
    bool prev_state = in_state;
    in_state = digitalRead(btnPin);

    if (prev_state == HIGH && in_state == LOW){
        button_clicked_time = millis();
        result = 0;
    }
    else if (prev_state == LOW && in_state == HIGH){
        if(millis() - button_clicked_time < 50){
            result = 0;
        }
        else if (millis() - button_clicked_time > 50 && millis() - button_clicked_time < 1000){
            result = 1;
        }
        else if(millis() - button_clicked_time > 1000 && millis() - button_clicked_time < 2000){
            result = 2;
        }
    }
    return result;
}
