#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>
#include <AsyncTCP.h>

AsyncWebServer server(80);

AsyncEventSource events("/events");

String processor(const String& var){
    return "";
}

void connectAP(){
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);
    int cnt = 0;
    while (WiFi.status() != WL_CONNECTED){
        delay(500);
        Serial.print(".");
        cnt++;
        if (cnt >20)
            break;
    }
    Serial.println(WiFi.localIP());
}