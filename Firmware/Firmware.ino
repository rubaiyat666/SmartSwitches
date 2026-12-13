

#include <WiFi.h>


const char* ssid = "";
const char* passWord = "";


WiFiServer server(80);

String header;

String output26State = "off";
String output27State = "off";

const int out26 = 26;
const int out27 = 27;


unsigned long currentTime = millis();
unsigned long previousTime = 0;
unsigned long timeoutTime = 2000;



void setup() {
  Serial.begin(115200);
  pinMode(out26, OUTPUT);
  pinMode(out27, OUTPUT);

  digitalWrite(out26 , LOW);
  digitalWrite(out27 , LOw);
  WiFi.begin(ssid,passWord);

  Serial.print("Connecting to:");
  Serial.println(ssid);
  while (WiFi.status() = !WL_Connected){
    delay(500);
    Serial.print(".");

  }
  Serial.println(".");
  Serial.println("WiFi connected");
  Serial.println("IP:");
  Serial.println(WiFi.localIp());
  server.begin(); 
  

}

void loop() {
  WiFiClient client = server.available(); // checking  for clients

  if (client){
    currentTime = millis();
    perviousTime = currentTime;
    Serial.println("New client")
    String currentline= "";

    //outputting cclient 
    while (client.connected() && currentTime - previousTime <= timeoutTime){
      currentTime = millis();
      if(client.available){
        char c = client.read();
        Serial.write(c);
        header += c;
        if (c == "\n"){
          if (currentLine.length() == 0){
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html")
            client.println("Connection:close")
            client.println();

            // turning the GPIOs on/off
            if (header.indexOf("GET/26/on") >= 0){
              Serial.println("GPIO26 ON");
              output26State = "on";
              digitalWrite(out26 , HIGH);

            }
            else if (header.indexOf("GET/26/off") >= 0 ){
              Serial.println("GPIO26 OFF");
              output26State = "off";
              digitalWrite(out26 , LOW);
            }
            else if (header.indexOf("GET/27/on") >= 0){
              Serial.println("GPIO27 ON");
              output27State = "on";
              digitalWrite(out27 , HIGH);
            }

            else if (header.indexOf("Get/27/off") >= 0){
              Serial.println("GPIO27 OFF");
              output27State = "off";
              digitalWrite(out27 , LOW);

            }

            //The webpage
            
                    




          break;
          
          }else {
            currentLine = "";

          }
        }else if (c != "\r") {
          currentline += c;

        }


      }

    }
    header = "";
    client.stop();
    Serial.println("Client Disconnected");
    Serial.println("");





  }
  
  

}
