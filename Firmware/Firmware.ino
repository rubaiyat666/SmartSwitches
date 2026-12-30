
#include <WiFi.h>



const char* ssid ="ReplaceWithSSID";

const char* password="RelpaceWithPass";



WiFiServer server(80);

String header;


const int RELAYS = 4;
const int relayPins[RELAYS] = {26, 27, 25, 33};

bool relayStates[RELAYS] = {false, false, false, false};

unsigned long currentTime = millis();


unsigned long previousTime= 0;
const long timeoutTime = 2000;


String getStateString() {


  String s= "";
  for (int i =0; i < RELAYS; i++){

    s += relayStates[i] ? "1" : "0";


  }

  return s;
}

void setup() {



  Serial.begin(115200);
  for (int i = 0; i < RELAYS; i++){


    pinMode(relayPins[i], OUTPUT);

    digitalWrite(relayPins[i], LOW);

  }

  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED){
    delay(500);

    Serial.print(".");


  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  server.begin();


}

void loop(){
  WiFiClient client = server.available();
  if (!client) return;

  currentTime = millis();
  previousTime = currentTime;

  header = "";

  String currentLine = "";

  while (client.connected() && currentTime - previousTime <= timeoutTime){


    currentTime = millis();
    
    if (client.available()){

      char c = client.read();
      header += c;

      if (c == '\n'){
        if (currentLine.length() == 0){
          
          

          int firstSpace = header.indexOf(' ');

          int secondSpace = header.indexOf(' ', firstSpace + 1);

          String method = (firstSpace >= 0) ? header.substring(0, firstSpace) : "";



          String path = (firstSpace >=0 && secondSpace > firstSpace)

                            ? header.substring(firstSpace + 1,secondSpace)
                            : "";

          if (method == "GET" && path == "/state"){

            
            
            client.println();
            client.print(getStateString());

          } else if (method == "POST" && path.startsWith("/toggle?id=")){

            int idx = path.substring(11).toInt();
            if (idx >= 0 && idx < RELAYS){

              relayStates[idx] = !relayStates[idx];

              digitalWrite(relayPins[idx], relayStates[idx] ? HIGH : LOW);


            }
            
            
            client.println();
            client.print(getStateString());
            
          } else {
            
            
            
            client.println();
            client.println(R"rawliteral(

              <!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta http-equiv="X-UA-Compatible" content="IE=edge">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>VOID</title>
  <body>


    <h1>VOID</h1>

    <p>AN ESP32 CLOUD CONTROLLER</p>
  
    <button  class ="btn" type= "button">OFF</button>
    <button class= "btn" type ="button">OFF</button>
    <button class ="btn"  type  ="button">OFF</button>
    <button class="btn"  type="button">OFF</button> 
  
    <a class ="devLink" href="https://voyage.hackclub.com/u/rubaiyat">DEVELOPER</a>
  
    <script>

      const buttons =document.getElementsByClassName("btn");

  
      function applyStateString(bits){

        for (let i=0; i<buttons.length && i<bits.length;  i++) {
          const isOn = bits.charAt(i) === "1";  

          buttons[i].textContent =isOn ? "ON" : "OFF";
          buttons[i].classList.toggle("btnIsOn", isOn);
          buttons[i].classList.toggle("btnIsOFF", !isOn);

        }
      }
  
      function toggleRelay(index){
        fetch("/toggle?id=" + index, { method: "POST" })
        .then(res=> res.text() )
        .then(bits => applyStateString(bits.trim()));


      }
  


      for (let i = 0; i < buttons.length; i++){

        buttons[i].addEventListener("click",() => toggleRelay(i));
      }
  
      fetch("/state")
      
      .then(res => res.text())
      .then(bits => applyStateString(bits.trim()));


    </script>

  </body>


  <style>


    * { box-sizing: border-box; }


    body {

      background-color:white;
      margin: 0;
      font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, Cantarell, 'Open Sans', 'Helvetica Neue', sans-serif;
      display: flex;
      
      flex-direction: column;
      align-items: center;
      justify-content: center;
      text-align: center;

      color:black;
      padding: 24px;
      min-height: 100vh;


    }


    h1 {

      font-weight: 550;
      font-size: 3em;
      letter-spacing: 2em;
      padding-left: 2em;
      margin: 0 0 40px 0;


    }


    p {

      color:#6b7280;
      letter-spacing: 0.15em;
      padding-left: 0.15em;
      font-size: 11px;
      max-width: 340px;

      margin: 0 0 32px 0;
      line-height: 1.6;


    }

    
    .btn{
      width: 220px;
      height: 40px;

      background-color:black;
      color:white;
      border: 1px solid black;
      border-radius: 6px;
      font-size: 12px;

      font-weight: 500;
      cursor: pointer;
      margin: 0 0 10px 0;
      transition: opacity 0.3s ease, transform 0.15s ease, background-color 0.2s ease, color 0.2s ease;


    }
    .btn.btnIsOn{

      background-color:white;
      color: black;
    }

    
    .btn:hover {
      
       opacity: 0.85; 
       
       }


    .btn:active {
      
       transform: scale(0.98);
       
        }


    .devLink{
      margin-top: 24px;
      font-size: 11px;
      letter-spacing: 0.15em;
      padding-left: 0.15em;

      color: #6b7280;
      text-decoration: none;
      border-bottom: 1px solid transparent;
      padding-bottom: 2px;
      transition: color 0.2s ease, border-color 0.2s ease;

    }
    .devLink:hover {

      color:black;
      border-bottom-color:black;


    }
  </style>
</head>

</html>


)rawliteral");
          }

          break;
        }
        currentLine= "";

      } else if (c != '\r') {

        currentLine  += c;


      }


    }


  }
<<<<<<< HEAD
}
=======


  client.stop();

}
>>>>>>> 4b7923f (Pushed the unpushed codes)
