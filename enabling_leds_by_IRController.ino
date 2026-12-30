#include <IRremote.hpp>

int RED_PIN = 13;
int GREEN_PIN  = 11;
int YELLOW_PIN  = 9;
int BLUE_PIN  = 7;
int WHITE_PIN  = 5;

const int irReceiverPin = 2;

int leds[] = {RED_PIN, GREEN_PIN, YELLOW_PIN, BLUE_PIN, WHITE_PIN};

void setup() {
    Serial.begin(9600);
    IrReceiver.begin(irReceiverPin, DISABLE_LED_FEEDBACK);
    
    for (int led : leds) {
      pinMode(led, OUTPUT);
      digitalWrite(led, LOW);
    }
}

void loop() {
    if (IrReceiver.decode()) {
       if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {

            int command = IrReceiver.decodedIRData.command;

            int selectedLed = -1;

            switch (command) {
                case 0x0C: selectedLed = 0; break;
                case 0x18: selectedLed = 1; break;
                case 0x5E: selectedLed = 2; break;
                case 0x08: selectedLed = 3; break;
                case 0x1C: selectedLed = 4; break;
                case 0x5A: {
                  for (int led : leds){
                    digitalWrite(led,LOW);
                  }
                } break;
            }

            if (selectedLed != -1) {
                for (int i = 0; i < 5; i++) {
                    digitalWrite(leds[i], i == selectedLed ? HIGH : LOW);
                }
            }
        }

        IrReceiver.resume();
    }
}