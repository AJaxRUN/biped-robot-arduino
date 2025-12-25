void move(int steps, int motor) {
  // To move each motor by the number of steps
  switch(motor) {
    case 0:m1Stepper.step(steps);break;
    case 1:m5Stepper.step(steps);break;
    case 2:m2Stepper.step(steps);break;
    case 3:m6Stepper.step(steps);break;
    case 4:m3Stepper.step(steps);break;
    case 5:m4Stepper.step(steps);break;
    default:break;
  }
}

void readOrientation() {
  Wire.beginTransmission(ADXL345);
  Wire.write(0x32); // Start with register 0x32 (ACCEL_XOUT_H)
  Wire.endTransmission(false);
  Wire.requestFrom(ADXL345, 6, true); // Read 6 registers total, each axis value is stored in 2 registers
  orientation[0] = ( Wire.read()| Wire.read() << 8); // X-axis value
  orientation[0] = orientation[0]/256; //For a range of +-2g, we need to divide the raw values by 256, according to the datasheet
  orientation[1] = ( Wire.read()| Wire.read() << 8); // Y-axis value
  orientation[1] = orientation[1]/256;
  orientation[2] = ( Wire.read()| Wire.read() << 8); // Z-axis value
  orientation[2] = orientation[2]/256;
}

void initiateLights() {
  digitalWrite(34, HIGH);  
  delay(1000); 
  digitalWrite(36, HIGH);  
  delay(1000); 
  digitalWrite(38, HIGH);                        
  digitalWrite(35, LOW);   
  digitalWrite(37, LOW);       
  digitalWrite(39, LOW);                    
}


void sendOrientation() {
//  sprintf(ort_data, "%d %d %d",orientation[0]*10000,orientation[1]*10000,orientation[2]*10000);
  ort_data = (String)orientation[0]+" "+(String)orientation[1]+" "+(String)orientation[2]+";";
  Serial.println(ort_data);
  Serial.end();
  Serial.begin(250000);
}

void waitForWifi() {
   while(!Serial.available())
    delay(1);
   while(Serial.read()!='!')
    delay(1);
}

void waitForInput()
{
  while(!Serial.available())
    delay(1);
}
















//void connectWifi() {
//  WiFi.mode(WIFI_STA);
//  WiFi.begin(ssid, password); //Connect to wifi
//  Serial.println("Connecting to Wifi");
//  while (WiFi.status() != WL_CONNECTED) {  
//    delay(400);
//    Serial.print(".");
//    delay(400);
//  }
//  Serial.println("");
//  Serial.print("Connected to ");
//  Serial.println(ssid);
//  Serial.print("IP address: ");
//  Serial.println(WiFi.localIP());  
//  server.begin();
//  Serial.print("Open Telnet and connect to IP:");
//  Serial.print(WiFi.localIP());
//  Serial.print(" on port ");
//  Serial.println(port);
//  WiFiClient client = server.available();
//  if (client) {
//      if(client.connected())
//      {
//        Serial.println("Client Connected");
//      }
//  }
//}
