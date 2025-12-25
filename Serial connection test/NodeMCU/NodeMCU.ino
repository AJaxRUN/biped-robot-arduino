#include<SoftwareSerial.h> //Included SoftwareSerial Library
//Started SoftwareSerial at RX and TX pin of ESP8266/NodeMCU
SoftwareSerial s(3,1);
String data;
void setup() {
  //Serial S Begin at 9600 Baud
  s.begin(9600);
 // Serial.begin(9600);
}

void loop() {
  if(s.available()) {
   data = s.readString();
//   Serial.println("hi"+data);
   s.println(data);
  }
}
