#include <Arduino.h>
#include "buttonheadlamp.h"
#include "leds.h"

int ledred = 26;
int ledgreen = 14;
bool isPulsateOn = false;

ButtonHeadLamp btn_led(13);
leds ledRED(26);
leds ledGREEN(14);

void setup()
{
  btn_led.start();
  Serial.begin(115200);
  pinMode(ledred, OUTPUT);
  pinMode(ledgreen, OUTPUT);
}
void loop()
{
  // put your main code here, to run repeatedly:
  switch (btn_led.check_state())
  {
  case 1:
    static int cnt = 0;
    if (cnt % 2 == 0) isPulsateOn = true;
    else{
      isPulsateOn = false;
      ledGREEN.turnOff(true);
    }
    cnt++;

    break;
  case 2:
    digitalWrite(ledred, !digitalRead(ledred));
    break;
  }
  // btn_led.check_fade();
  if (isPulsateOn)
  {
    ledGREEN.pulsate(10);
  }
}
