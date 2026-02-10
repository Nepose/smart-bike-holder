//--------------------------------------------------------------------------------------------
//                                         LIBRARIES
//--------------------------------------------------------------------------------------------
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Arduino_JSON.h>


//--------------------------------------------------------------------------------------------
//                                         VARIABLES
//--------------------------------------------------------------------------------------------
#define SS_PIN D8
#define RST_PIN D0

MFRC522 rfid(SS_PIN, RST_PIN);

MFRC522::MIFARE_Key key;

// Init array that will store new NUID
byte nuidPICC[4];

Servo myservo;
int pos = 0;

bool state = false;

//String password = "1234"; // change password
String input_password;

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
void getDevicesData(struct_message* myData, int id){
  
    
    if(WiFi.status()== WL_CONNECTED){
      WiFiClient client;
     HTTPClient http;

      String getData = serverName + "/devices/" + String(id);

     http.begin(client, getData.c_str());
     
       
     int httpResponseCode = http.GET();
     
     if (httpResponseCode>0) {
//       Serial.print("HTTP Response code: ");
//      Serial.println(httpResponseCode);
     String payload = http.getString();
//       Serial.println(payload);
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
  
  SPI.begin(); // Init SPI bus
  rfid.PCD_Init(); // Init MFRC522
  Serial.println();
  Serial.print(F("Reader :"));
  rfid.PCD_DumpVersionToSerial();

  for (byte i = 0; i < 6; i++) 
  {
    key.keyByte[i] = 0xFF;
  }
  Serial.println();
  Serial.println(F("This code scan the MIFARE Classic NUID."));
  Serial.print(F("Using the following key:"));
  printHex(key.keyByte, MFRC522::MF_KEY_SIZE);
  myservo.attach(5);
}


//--------------------------------------------------------------------------------------------
//                                         MAIN LOOP (RUN REPEATEDLY)
//--------------------------------------------------------------------------------------------
void loop() {
  getDevicesData(&myData,1);
  // Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
  if ( ! rfid.PICC_IsNewCardPresent())
    return;

  // Verify if the NUID has been readed
  if ( ! rfid.PICC_ReadCardSerial())
    return;

  Serial.print(F("PICC type: "));
  MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
  Serial.println(rfid.PICC_GetTypeName(piccType));

  // Check is the PICC of Classic MIFARE type
  if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI &&
      piccType != MFRC522::PICC_TYPE_MIFARE_1K &&
      piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
    Serial.println(F("Your tag is not of type MIFARE Classic."));
    return;
  }

  if (rfid.uid.uidByte[0] != nuidPICC[0] ||
      rfid.uid.uidByte[1] != nuidPICC[1] ||
      rfid.uid.uidByte[2] != nuidPICC[2] ||
      rfid.uid.uidByte[3] != nuidPICC[3] )
  {
    Serial.println(F("A new card has been detected."));

    // Store NUID into nuidPICC array
    for (byte i = 0; i < 4; i++)
    {
      nuidPICC[i] = rfid.uid.uidByte[i];
    }

    Serial.println(F("The NUID tag is:"));
    Serial.print(F("In hex: "));
    printHex(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();
    Serial.print(F("In dec: "));
    printDec(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();
   
    check(&myData);
  }
  else Serial.println(F("Card read previously."));

  // Halt PICC
  rfid.PICC_HaltA();

  // Stop encryption on PCD
  rfid.PCD_StopCrypto1();
}


//--------------------------------------------------------------------------------------------
//                                         FUNCTIONS
//--------------------------------------------------------------------------------------------
//Helper routine to dump a byte array as hex values to Serial
void printHex(byte *buffer, byte bufferSize)
{
  for (byte i = 0; i < bufferSize; i++)
  {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}

//Helper routine to dump a byte array as dec values to Serial
void printDec(byte *buffer, byte bufferSize)
{
  for (byte i = 0; i < bufferSize; i++)
  {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], DEC);
    input_password[i] = buffer[i];
  }
}

void check(struct_message *myData) {
  
        if(String(myData->codeFromUser) == input_password)
        {
          Serial.println("password is correct");
          delay(2000);
          change();    
        } else
        {
          Serial.println("password is incorrect, try again");
          delay(5000);
        }
        input_password = ""; // clear input password
}

void change() {
  if (state){
    for (pos = 0; pos <= 180; pos +=1)
    {
      myservo.write(pos);
      delay(15);
    }
    state = true;
  }
  if (!state) {
    for (pos = 180; pos >= 0; pos -= 1)
    {
      myservo.write(pos);
      delay(15);
    }
    state = false;
  }
}
