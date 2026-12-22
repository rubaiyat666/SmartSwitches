#include <WiFi.h>

const char* ssid = "ReplaceWithSSID";
const char* passWord = "ReplaceWithPassword";

WiFiServer server(80);

String header;

const int pins[4] = {26 , 27 , 14, 12};
bool states[4] = { false , false, false , false};
bool activeLow = false ;

unsigned long currentTime =0;
unsigned long previousTime= 0;
const unsigned long timeoutTime = 2000;

const char PAGE_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta http-equiv="X-UA-Compatible" content="IE=edge">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>VOID</title>
  
</head>
<body>
  
  <h1>VOID</h1>

  <p> AN ESP32 CLOUD CONTROLLER </p>
  
  <button class="btn"  type ="button" onclick="toggleRelay(0)">OFF</button>
  <button  class = "btn" type ="button" onclick ="toggleRelay(1)">OFF</button>
  <button class="btn" type="button" onclick ="toggleRelay(2)">OFF</button>
  <button   class ="btn " type ="button" onclick="toggleRelay(3)">OFF</button>

  
  
  <a class = "devLink" href="https://voyage.hackclub.com/u/rubaiyat">
    DEVELOPER
  </a>
  <style>
    *{
      box-sizing: border-box;
    }
    body {
      background-color: White;
      margin:0 ;
      font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, 'Open Sans', 'Helvetica Neue', sans-serif;
      display:flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      text-align:center;

      color:black;
      padding:24px;
      min-height:100vh;
      
    }
    
    
    h1 {
     font-weight: 550; 
     font-size:3em;
     letter-spacing: 2em;
     padding-left:2em;
     margin: 0 0 40px 0;
     
    }
    .btn {
      
      width: 220px;
      height: 40px;
      background-color: black;
      color:white;
      border:1px solid black;
      border-radius: 6px;
      
      font-size:12px;
      font-weight:500;
      cursor:pointer; 
      margin: 0 0 10px 0;  

      
      transition: opacity 0.3s ease , transform 0.15s ease;


    }
    .btn:hover {
    opacity: 0.85;

    }
    .btn:active{
      transform: scale(0.98);

    }
    .devLink:hover {
      color: black;
      border-bottom-color: black;
    }

    p {
      color: #6b7280;
      letter-spacing: 0.15em;
      padding-left:0.15em;
      font-size:11px;
      max-width: 340px;
      margin: 0 0 32px 0;
      line-height: 1.6px;
    }

    .devLink {
      margin-top: 24px;
      font-size: 11px;
      letter-spacing: 0.15em;
      padding-left: 0.15em;
      color: #6b7280;
      text-decoration:none;
      border-bottom:1px solid transparent;
      padding-bottom:2px;
      transition:color 0.2s ease, border-color 0.2s ease;

    }
    .devLink:hover{
      color: black;
      border-bottom-color: black;
    }

  </style>

  <script>
    var buttons = document.getElementsByClassName("btn");
    function applyStateString(bits){
      var i = 0;
      while(i<buttons.length && i<bits.length){
        if (bits.charAt(i) === "1"){
          buttons[1].textContent= "ON";
          buttons[1].className = "btnIsOn";

        }
        else {
          buttons[1].textContent= "OFF";
          buttons[1].className = "btnIsOFF";
        }
        i=1+i;

      }
    }

    function toggleRelay(index) {
      
      fetch("/toggle?id" + index, {method:"POST"})
      .then(function(response){return response.text();})
      .then(function(bits) { applyStateString(bits.trim());});

    }
    
    fetch("/state")

    .then(function(response) {return respomse.text();})
    .then(function(bits) { applyStateString(bits.trim());});

    
  </script>
  

  
  
  
</body>
</html>
)rawliteral";

void writeRelayPin(int index, bool on) {
  states[index] = on;
  if (activeLow) {
    if (on) {

      digitalWrite(pins[index], LOW);
    } else {

      digitalWrite(pins[index], HIGH);
    }

  } else {
    if (on) {
      digitalWrite(pins[index], HIGH);

    } else {


      digitalWrite(pins[index], LOW);
    }

  }
}

String getStateBits() {
  String bits = "";

  for (int i = 0; i < 4; i++) {


    if (states[i]) {

      bits = bits + "1";

    } else {
      bits = bits + "0";


    }
  }
  return bits;
}

int parseToggleId(String req) {
  int pos = req.indexOf("POST /toggle?id=");


  if (pos < 0) {
    return -1;
    
  }
  int start = pos + 16;

  char ch = req.charAt(start);

  if (ch == '0') return 0;
  if (ch == '1') return 1;
  if (ch == '2') return 2;
  if (ch == '3') return 3;
  return -1;
}

void setup() {

  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    
    pinMode(pins[i], OUTPUT);

    writeRelayPin(i, false);
  }

  WiFi.begin(ssid, passWord);

  Serial.print("Connecting to:");
  Serial.println(ssid);
  while (WiFi.status() != WL_CONNECTED) {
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
  NetworkClient client = server.accept();

  if (client) {

    currentTime = millis();
    previousTime = currentTime;

    Serial.println("New client");
    String currentLine = "";
    header = "";

    while (client.connected() && currentTime - previousTime <= timeoutTime) {

      currentTime = millis();
      if (client.available()) {

        char c = client.read();
        Serial.write(c);

        header = header + c;


        if (c == '\n') {
          if (currentLine.length() == 0) {
            int toggleId = parseToggleId(header);

            if (toggleId >= 0) {
              if (states[toggleId]) {

                writeRelayPin(toggleId, false);
              } else {
                writeRelayPin(toggleId, true);

              }
              String body = getStateBits();

            
              client.println("HTTP/1.1 200 OK");
              client.println("Content-Type: text/plain");
              client.println("Connection: close");
              client.println();
              client.print(body);
            } else if (header.indexOf("GET /state ") >= 0) {

              String body = getStateBits();

              client.println("HTTP/1.1 200 OK");
              client.println("Content-Type: text/plain");
              client.println("Connection: close");
              client.println();
              client.print(body);
            } else {

              client.println("HTTP/1.1 200 OK");
              client.println("Content-Type: text/html");
              client.println("Connection: close");
              client.println();
              client.print(FPSTR(PAGE_HTML));
            }
            break;
          } else {

            currentLine = "";
          }
        } else if (c != '\r') {

          currentLine = currentLine + c;
        }
      }
    }

    header = "";
    client.stop();

    Serial.println("Client Disconnected");
    Serial.println("");
  }
}
