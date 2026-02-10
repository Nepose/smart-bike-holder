//--------------------------------------------------------------------------------------------
//                                         LIBRARIES
//--------------------------------------------------------------------------------------------
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Arduino_JSON.h>

//--------------------------------------------------------------------------------------------
//                                         VARIABLES
//--------------------------------------------------------------------------------------------
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 16, 2);
bool first = true;
bool second = true;
int quantity = 0;


typedef struct struct_message {
  int ID;
  bool isOpen;
  int codeFromUser;
  } struct_message;
const char* ssid = "PLAY_Swiatlowodowy_12E2";
const char* password = "4fE7vqetqVe#";
//const char* ssid = "iPhone (Adam)";
//const char* password = "hejkanaklejka";
String serverName = "http://192.168.0.37:3001";

struct_message myData;



uint8_t broadcastAddress1[] = {0xC8,0xC9,0xA3,0x09,0xE8,0x3F};//CING_CIONG
uint8_t broadcastAddress0[] = {0xCC,0x50,0xE3,0xC7,0x3A,0x10};//LOLIN
void getDevicesData(struct_message* myData, int id){
  
    
    if(WiFi.status()== WL_CONNECTED){
      WiFiClient client;
     HTTPClient http;

      String getData = serverName + "/devices/" + String(id);

     http.begin(client, getData.c_str());
     
       
     int httpResponseCode = http.GET();
     
     if (httpResponseCode>0) {
       Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
       String payload = http.getString();
       Serial.println(payload);
       JSONVar jsonDoc;
       jsonDoc = JSON.stringify(payload);
      myData->ID=jsonDoc["id"];
       myData->isOpen=jsonDoc["isOpen"];
        myData->codeFromUser=jsonDoc["codeFromUser"];
     }
     else {
       Serial.print("Error code: ");
       Serial.println(httpResponseCode);
    }
      http.end();
    }
   else {
      Serial.println("WiFi Disconnected");
   }
  
}

void sendJSONData(struct_message* myData) {

  JSONVar jsonDoc;
  jsonDoc["ID"] = myData->ID;
  jsonDoc["isOpen"] = myData->isOpen;
  jsonDoc["codeFromUser"] = myData->codeFromUser;


  String jsonString = JSON.stringify(jsonDoc);

      WiFiClient client;


  HTTPClient http;

  String send_Data = serverName + "/sendData";

  http.begin(client, send_Data);
  http.addHeader("Content-Type", "application/json");
  int httpResponseCode = http.POST(jsonString);


  String response = http.getString();

  
  Serial.print("HTTP Response Code: ");
  Serial.println(httpResponseCode);
  Serial.print("Odpowiedź z serwera: ");
  Serial.println(response);

  http.end();
}


//--------------------------------------------------------------------------------------------
//                                         SETUP (RUN ONCE)
//--------------------------------------------------------------------------------------------
void setup() {
  Serial.begin(9600);
  


 
   WiFi.begin(ssid, password);
  Serial.println("Connecting");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());
 
  Serial.println("Timer set to 5 seconds (timerDelay variable), it will take 5 seconds before publishing the first reading.");
  
  lcd.begin(16,2);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(1,0);
  lcd.print("ILOSC MEJSC: ");
  lcd.setCursor(2,1);
  lcd.print("PROJEKT BAJK");
  lcd.setCursor(15,0);


}


//--------------------------------------------------------------------------------------------
//                                         MAIN LOOP (RUN REPEATEDLY)
//--------------------------------------------------------------------------------------------
void loop() {
    getDevicesData(&myData,1);
    delay(6000);
  if(!first)
  {
    quantity++;
  }
  if(!second)
  {
    quantity++;
  }
 
}
