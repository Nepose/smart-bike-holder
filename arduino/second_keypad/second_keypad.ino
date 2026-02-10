//--------------------------------------------------------------------------------------------
//                                         LIBRARIES
//--------------------------------------------------------------------------------------------
#include <Wire.h>
#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>


//--------------------------------------------------------------------------------------------
//                                         VARIABLES
//--------------------------------------------------------------------------------------------
const int ROW_NUM = 4;
const int COLUMN_NUM = 3;

char keys[ROW_NUM][COLUMN_NUM] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte pin_rows[ROW_NUM] = {16, 10, 9, 0};
byte pin_column[COLUMN_NUM] = {2, 14, 12};

Keypad keypad = Keypad( makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM );

const String password = "1234"; // change password
String input_password;

LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 16, 2);

Servo myservo;
int pos = 0;

bool state = false;

//--------------------------------------------------------------------------------------------
//                                         SETUP (RUN ONCE)
//--------------------------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  input_password.reserve(4);
  lcd.begin(16,2);
  lcd.init();
  lcd.backlight();
  myservo.attach(13);
}


//--------------------------------------------------------------------------------------------
//                                         MAIN LOOP (RUN REPEATEDLY)
//--------------------------------------------------------------------------------------------
void loop() {
  char key = keypad.getKey();

  if (key)
  {
    Serial.println(key);
    lcd.setCursor(0,0);
    lcd.print(key);

    if(key == '*')
    {
      input_password = ""; // clear input password
      lcd.clear();
    } else
      if(key == '#')
      {
        lcd.setCursor(0,1);
        if(password == input_password)
        {
          Serial.println("password is correct");
          lcd.print("Correct");
          delay(2000);
          change();    
        } else
        {
          Serial.println("password is incorrect, try again");
          lcd.print("Incorrect");
          delay(5000);
        }
        lcd.clear();
        input_password = ""; // clear input password
      } else {
        input_password += key; // append new character to input password string
      }
  }

}


//--------------------------------------------------------------------------------------------
//                                         FUNCTIONS
//--------------------------------------------------------------------------------------------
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
