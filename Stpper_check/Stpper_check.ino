
#include <Stepper.h>

const int stepsPerRevolution = 2048;  // change this to fit the number of steps per revolution
// for your motor

// initialize the stepper library on pins 8 through 11:
int i=0;
Stepper m4Stepper(stepsPerRevolution, 10,11, 12, 13);
Stepper m2Stepper(stepsPerRevolution, 6, 7, 8, 9);
Stepper m1Stepper(stepsPerRevolution, 2, 3, 4, 5);
Stepper m3Stepper(stepsPerRevolution, 22, 23, 24, 25);
Stepper m5Stepper(stepsPerRevolution, 26, 27, 28, 29);
Stepper m6Stepper(stepsPerRevolution, 30, 31, 32, 33);
void setup() {
  
  // set the speed at 60 rpm:
  m1Stepper.setSpeed(15);
  m2Stepper.setSpeed(15);
  m3Stepper.setSpeed(15);
  m4Stepper.setSpeed(15);
  m5Stepper.setSpeed(15);
  m6Stepper.setSpeed(15);
//  miStepper.setSpeed(10);
  Serial.begin(9600);
  // initialize the serial port:
//  Serial.begin(9600);
}

void loop() {
  // step one revolution  in one direction:
//  if(Serial.available()) {
      move();
      //move(-200);
//    }
}
