#include <LiquidCrystal.h>
#include <Keypad.h>

#define buzzer 13

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const byte ROWS = 4;
const byte COLS = 4;

const int redLed = 7;
const int greenLed = 6;

byte rowPins[ROWS] = {A5, A4, A3, A2}; //connect to the row pinouts of t hekeypad
byte colPins[COLS] = {A1, A0, 8, 9};

char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'} };

String password = "1234";

String enteredPassword = "";

Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins,ROWS, COLS);

void setup(){
  Serial.begin(9600);

  lcd.begin(16,2);

  lcd.print(" Enter password ");

  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);

  digitalWrite(buzzer, LOW);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  char customKey = customKeypad.getKey();

  if (customKey != NO_KEY) {
    if (customKey >= '0' && customKey <= '9') {
        tone(buzzer, 1000);
        delay(200);
        noTone(buzzer);

        enteredPassword += customKey;

        lcd.setCursor(0, 1);
        for (int i = 0; i < enteredPassword.length(); i++) {
          lcd.print('*');
        } 
    }
  }

  switch(customKey){
    case '#':
      if (enteredPassword == password){
        tone(buzzer, 2500);
        delay(600);
        noTone(buzzer);

        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("Acces permitted");

        digitalWrite(greenLed, HIGH);
      }
      else{
        tone(buzzer, 1000);
        delay(600);
        noTone(buzzer);
        
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("Acces prohibited");

        digitalWrite(redLed, HIGH);
      }

      delay(3000);

      digitalWrite(greenLed, LOW);
      digitalWrite(redLed, LOW);

      enteredPassword = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter password");
      break;
    case '*':
      enteredPassword = "";
      lcd.setCursor(0, 1);
      lcd.print("                ");
      break;
  }
  
}