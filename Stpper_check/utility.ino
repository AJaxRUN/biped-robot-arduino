void move() {
  // To move each motor by the number of steps
  m1Stepper.step(10);delay(500);
  m2Stepper.step(-10);delay(500);
  m3Stepper.step(10);delay(500);
  m4Stepper.step(-10);delay(500);
  m5Stepper.step(-10);delay(500);
  m6Stepper.step(-10);delay(500);
  m1Stepper.step(-10);delay(500);
  m2Stepper.step(10);delay(500);
  m3Stepper.step(-10);delay(500);
  m4Stepper.step(10);delay(500);
  m5Stepper.step(10);delay(500);
  m6Stepper.step(10);delay(500);
//m1Stepper.step(-60);
//delay(500);
//m2Stepper.step(60);
//delay(500);
//m1Stepper.step(60);
//delay(500);
//m2Stepper.step(-60);
//delay(500);
//alternate(0);
//alternate(1);
}

void alternate(int k) {
  if(k==0) {
  for(i=0;i<35;i++) {
    m1Stepper.step(5);
    m5Stepper.step(-2);
    m2Stepper.step(5);
    m6Stepper.step(-2);
    }
}
else {
   for(i=0;i<35;i++) {
    m2Stepper.step(-5);
    m6Stepper.step(-2);
    m1Stepper.step(-5);
    m5Stepper.step(2);
    }
  }
  delay(1000);
}
