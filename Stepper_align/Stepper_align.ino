#include <Stepper.h>

const int stepsPerRevolution = 2048; 

Stepper myStepper(stepsPerRevolution, 8, 9, 10, 11);
//Stepper miStepper(stepsPerRevolution, 4, 5, 6, 7);

void setup() {
  // set the speed at 60 rpm:
  myStepper.setSpeed(10);
//  miStepper.setSped(10);
  // initialize the serial port:
  Serial.begin(9600);
}

void loop() {
  if(Serial.available()) {
  int a = Serial.readString().toInt();
  Serial.println(a);
  myStepper.step(a);
  }
  
}
