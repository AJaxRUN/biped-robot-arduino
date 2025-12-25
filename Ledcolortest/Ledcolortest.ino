// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(34, OUTPUT);
  pinMode(35, OUTPUT);
  pinMode(36, OUTPUT);
  pinMode(37, OUTPUT);
  pinMode(38, OUTPUT);
  pinMode(39, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(34, HIGH);  
  delay(1000); 
  digitalWrite(36, HIGH);  
  delay(1000); 
  digitalWrite(38, HIGH);                        
  digitalWrite(35, LOW);   
  digitalWrite(37, LOW);       
  digitalWrite(39, LOW);                       
}
