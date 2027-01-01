#include <IRremote.hpp>

const int irReceiverPin = 2;
int redPin = 5;
int greenPin = 10;
int bluePin = 9;

struct IRCodeToRGB{
  int irCode;
  int rgb[3];
};

IRCodeToRGB colors[] = {
  {4, {255,0,0}}, //red
  {5, {0,255,0}}, //green
  {6, {0,0,255}}, //blue

  {8, {255,100,0}},//orange
  {9, {55,190,0}}, //green
  {10, {0,100,255}}, //blue

  {12, {255,180,0}},//orange
  {13, {0,230,255}},//aqua
  {14, {240,0,255}},//violet

  {16, {255,210,0}},//orange
  {17, {25,150,180}},//turquoise
  {18, {255,90,240}},//violet

  {20, {255,240,0}},//yellow
  {21, {15,115,145}},//turquoise
  {22, {255,90,245}},//pink
};

void setColor(int red, int green, int blue){
  #ifdef COMMON_ANODE
    red = 255 - red;
    green = 255 - green;
    blue = 255 - blue;
  #endif
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void setup() {
    Serial.begin(9600);
    IrReceiver.begin(irReceiverPin, DISABLE_LED_FEEDBACK);

    pinMode(redPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
    pinMode(bluePin, OUTPUT);
}

void loop() {
    if (IrReceiver.decode()) {
      if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
        int command = IrReceiver.decodedIRData.command;

        Serial.print("Command: ");
        Serial.print(IrReceiver.decodedIRData.command);

        for (int i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
          if (colors[i].irCode == command) {
            setColor(colors[i].rgb[0],colors[i].rgb[1],colors[i].rgb[2]);
            break;
          }
        }    

        if (command == 2) {
          digitalWrite(redPin,LOW);
          digitalWrite(greenPin,LOW);
          digitalWrite(bluePin,LOW);
        }

       }

        IrReceiver.resume();
    }
}
