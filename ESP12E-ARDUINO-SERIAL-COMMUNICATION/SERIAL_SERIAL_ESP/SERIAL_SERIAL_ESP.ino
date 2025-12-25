#include<SoftwareSerial.h> //Included SoftwareSerial Library
//Started SoftwareSerial at RX and TX pin of ESP8266/NodeMCU
SoftwareSerial s(3,1);

void setup() {
  // Open serial communications and wait for port to open:
  s.begin(115200);
  s.write("Outside");
  while (!s) {
    s.write("Waiting..");
    // wait for serial port to connect. Needed for native USB port only
  }
}

void loop() { // run over and over
  if (s.available()) {
    s.write("Inside");
    s.write(Serial.read());
  }
}
