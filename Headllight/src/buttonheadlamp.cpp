#include "buttonheadlamp.h"
#include <Arduino.h>

extern int ledred;
extern int ledgreen;


void ButtonHeadLamp::check_fade(){
    if(in_state == LOW && millis() - button_clicked_time > 2000){
        static int count = 0;
        analogWrite(ledgreen, count);
        delay(20);

        if(count >= 255){
            count = 0;
            analogWrite(ledgreen, 0);
            delay(2000);
        }
        count ++;


    }
}