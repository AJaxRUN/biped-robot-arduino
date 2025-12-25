#include<SoftwareSerial.h> //Included SoftwareSerial Library
//Started SoftwareSerial at RX and TX pin of ESP8266/NodeMCU
SoftwareSerial s(3,1);

void setup() {
  //Serial S Begin at 9600 Baud
  s.begin(9600);
  s.write("Hii");
}

void loop() {
  //Write '123' to Serial
  s.write("123\n");
  delay(1000);
}
