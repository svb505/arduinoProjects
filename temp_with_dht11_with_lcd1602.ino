#include <DHT.h>
#include <LiquidCrystal.h>

#define DHT11PIN 8
#define RED_PIN A2
#define YELLOW_PIN A1
#define BLUE_PIN A0

DHT dht(DHT11PIN, DHT11);
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

byte thermometer[8] = {
    B00100,
    B01010,
    B01010,
    B01010,
    B01110,
    B11111,
    B11111,
    B01110
};

byte waterDrop[8] = {
    B00100,
    B00100,
    B01010,
    B01010,
    B10001,
    B10001,
    B10001,
    B01110
};

void setup(){
  Serial.begin(9600);
  dht.begin();
  lcd.begin(16,2);
  lcd.createChar(0, thermometer);
  lcd.createChar(1, waterDrop);

  pinMode(RED_PIN,OUTPUT);
  pinMode(YELLOW_PIN,OUTPUT);
  pinMode(BLUE_PIN,OUTPUT);
}

void loop(){
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (temperature < 20){
    digitalWrite(RED_PIN,LOW);
    digitalWrite(YELLOW_PIN,LOW);
    digitalWrite(BLUE_PIN,HIGH);
  }
  else if (temperature >= 20 && temperature < 30){
    digitalWrite(RED_PIN,LOW);
    digitalWrite(YELLOW_PIN,HIGH);
    digitalWrite(BLUE_PIN,LOW);
  }
  else{
    digitalWrite(RED_PIN,HIGH);
    digitalWrite(YELLOW_PIN,LOW);
    digitalWrite(BLUE_PIN,LOW);
  }

  lcd.setCursor(0,0);
  lcd.print("Temp=");
  lcd.print(temperature);
  lcd.print("C ");
  lcd.write(byte(0));
  
  lcd.setCursor(0,1);

  lcd.print("HUMD=");
  lcd.print(humidity);
  lcd.print("% ");
  lcd.write(byte(1));
}