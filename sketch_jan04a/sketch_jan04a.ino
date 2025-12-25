#include<ESP8266WiFi.h>
String inbt;
void setup() {
  Serial.begin(9600);
}

void loop() {
 if(Serial.available()>0) {
    inbt = Serial.readString();
    Serial.print(inbt);
 }
}
