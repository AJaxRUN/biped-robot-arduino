#include <ESP8266WiFi.h>
#include<SoftwareSerial.h>
#define SendKey 0  //Button to send data Flash BTN on NodeMCU
SoftwareSerial s(3,1);
String data;
char buff;
int port = 5000;  //Port number
WiFiServer server(port);

//Server connect to WiFi Network
const char *ssid = "Raman";  //Enter your wifi SSID
const char *password = "raman1818";  //Enter your wifi Password
int count=0;
//=======================================================================
//                    Power on setup
//=======================================================================
void setup()
{
//   Serial.begin(9600);
  pinMode(SendKey,INPUT_PULLUP);  //Btn to send data
//  Serial.println();
  s.begin(250000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password); //Connect to wifi
 
  // Wait for connection  
  s.println("Connecting to Wifi");
  while (WiFi.status() != WL_CONNECTED) {  
    delay(500);
    s.print(".");
    delay(500);
  }

  s.println("");
  s.print("Connected to ");
  s.println(ssid);

  s.print("IP address: ");
  s.println(WiFi.localIP());  
  server.begin();
  s.print("Open Telnet and connect to IP:");
  s.print(WiFi.localIP());
  s.print(" on port ");
  s.println(port);

}

void loop()
{
  WiFiClient client = server.available();
  if (client) {
    if(client.connected())
    {
      client.setNoDelay(true);
      s.println("Client Connected!");
    }
   
    while(client.connected()){      
//      while(client.available()){
        // read data from the connected client
//        while(s.available())
//         while(s.available()){
//           client.write(s.read());
//         }
//      {
       //data = s.readString();
        //s.println(data);
        
        data = "";
        while(!s.available())
          delay(1);
//        data = s.readStringUntil(';');
        buff = s.read();
        while(buff!=';') {
          data += buff;
          buff = s.read();
        }
        
        data += ";";
//        data = s.readStringUntil(';');
//        client.println(data);
//
//        data = "";
//        while(!client.available()) 
//          delay(1);
//        buff = client.read();
//        while(buff!=';') {
//          data += buff;
//          buff = client.read();
//        }
//        data+=";";
//       data = client.readStringUntil(';');
       s.println(data);
      }
         
    client.stop();
    s.println("Client disconnected"); 
  } 
}  
