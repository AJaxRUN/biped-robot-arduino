
#include <Stepper.h>
#include <Wire.h>  // Wire library - used for I2C communication

const int stepsPerRevolution = 2048;  // change this to fit the number of steps per revolution for your motor
// initialize the stepper library on pins 8 through 11:
Stepper m3Stepper(stepsPerRevolution, 10,11, 12, 13);
Stepper m2Stepper(stepsPerRevolution, 6, 7, 8, 9);
Stepper m1Stepper(stepsPerRevolution, 2, 3, 4, 5);
Stepper m4Stepper(stepsPerRevolution, 22, 23, 24, 25);
Stepper m5Stepper(stepsPerRevolution, 26, 27, 28, 29);
Stepper m6Stepper(stepsPerRevolution, 30, 31, 32, 33);
int ADXL345 = 0x53; // The ADXL345 sensor I2C address
float orientation[3];// Outputs
int selectMotor = 0;
int val=1;
String temp;
int flag=0;
int steps;
int i,j;
String ort_data, motor_data;
char buff;

void setup() {

  Serial.begin(250000); // Initiate serial communication for printing the results on the Serial monitor
  
  // set the speed at 60 rpm:
  m1Stepper.setSpeed(15);
  m2Stepper.setSpeed(15);
  m3Stepper.setSpeed(15);
  m4Stepper.setSpeed(15);
  m5Stepper.setSpeed(15);
  m6Stepper.setSpeed(15);
  pinMode(34, OUTPUT);
  pinMode(35, OUTPUT);
  pinMode(36, OUTPUT);
  pinMode(37, OUTPUT);
  pinMode(38, OUTPUT);
  pinMode(39, OUTPUT);
  Wire.begin(); // Initiate the Wire library
  // Set ADXL345 in measuring mode
  Wire.beginTransmission(ADXL345); // Start communicating with the device 
  Wire.write(0x2D); // Access/ talk to POWER_CTL Register - 0x2D
  // Enable measurement
  Wire.write(8); // (8dec -> 0000 1000 binary) Bit D3 High for measuring enable 
  Wire.endTransmission();
  delay(10);
  initiateLights();
  Serial.print("Waiting for Input");
  waitForWifi();
  
}

void loop() {
  // step one revolution  in one direction:
//  if(selectMotor>5){
//    selectMotor = 0;
//    val = -val;
//  }
  readOrientation();
//  delay(10);
  sendOrientation();
//  delay(10);
  buff = "";
//  motor_data="";
  waitForInput();
//  delay(10);
//  while(Serial.available()) {
//    buff = Serial.read();
//    if(buff ==';') 
//      break;
//    else
//       motor_data += buff;
//      
//    }
//    buff = Serial.read();
//  while(buff!=';') {
//    buff = Serial.read();
//    motor_data += buff;
//  }
   
//   motor_data= Serial.readString();
 
//  motor_data = Serial.readStringUntil(';');
//  if(motor_data == "stop") {
//    delay(1000000);
//  }
  motor_data = Serial.readStringUntil(';');
  j=0;
  temp="";
  motor_data += ";";
  for(i=0;i<motor_data.length();i++) {
      if(motor_data.charAt(i)!=' ' && i!=motor_data.length()-1)
      {
        temp += motor_data.charAt(i);
       }
      else {
        flag = (int)(temp.toFloat());
        move(flag,j);
        temp = "";
        j++;
      }
}
}
