

#include <WiFi.h>


const char* ssid = "Litupori";
const char* passWord = "rubaiyat3724";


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
  digitalWrite(out27 , LOW);
  WiFi.begin(ssid,passWord);

  Serial.print("Connecting to:");
  Serial.println(ssid);
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");

  }
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP:");
  Serial.println(WiFi.localIP());
  server.begin(); 
  

}

void loop() {
  WiFiClient client = server.available(); // checking  for clients

  if (client){
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("New client");
    String currentLine= "";

    //outputting cclient 
    while (client.connected() && currentTime - previousTime <= timeoutTime){
      currentTime = millis();
      if(client.available()){
        char c = client.read();
        Serial.write(c);
        header += c;
        if (c == '\n'){
          if (currentLine.length() == 0){
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection:close");
            client.println();

            // turning the GPIOs on/off
            if (header.indexOf("GET /26/on") >= 0){
              Serial.println("GPIO26 ON");
              output26State = "on";
              digitalWrite(out26 , HIGH);

            }
            else if (header.indexOf("GET /26/off") >= 0 ){
              Serial.println("GPIO26 OFF");
              output26State = "off";
              digitalWrite(out26 , LOW);
            }
            else if (header.indexOf("GET /27/on") >= 0){
              Serial.println("GPIO27 ON");
              output27State = "on";
              digitalWrite(out27 , HIGH);
            }

            else if (header.indexOf("GET /27/off") >= 0){
              Serial.println("GPIO27 OFF");
              output27State = "off";
              digitalWrite(out27 , LOW);

            }

            
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            
            
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #d10808; border: 2px; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println(".button2 {background-color: #3b0dba;}</style></head>");
            
            
            client.println("<body><h1>ESP32 Web Server</h1>");
            
            
            client.println("<p>GPIO 26 - State " + output26State + "</p>");
               
            if (output26State=="off") {
              client.println("<p><a href=\"/26/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/26/off\"><button class=\"button button2\">OFF</button></a></p>");
            } 
               
            
            client.println("<p>GPIO 27 - State " + output27State + "</p>");
           
            if (output27State=="off") {
              client.println("<p><a href=\"/27/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/27/off\"><button class=\"button button2\">OFF</button></a></p>");
            }
            client.println("</body></html>");
            
            
            client.println();


                    




            break;
          
          } else {
            currentLine = "";

          }
        } else if (c != '\r') {
          currentLine += c;

        }


      }

    }
    header = "";
    client.stop();
    Serial.println("Client Disconnected");
    Serial.println("");





  }
  
  

}
