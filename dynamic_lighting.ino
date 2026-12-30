#define PIN_PHOTO_SENSOR A0

int leds[] = {13, 8};

void setup() {
  for (int led : leds){
    pinMode(led, OUTPUT);
  }

}

void loop() {
  int val = analogRead(PIN_PHOTO_SENSOR);

  if (val < 600){
    for (int led : leds) digitalWrite(led,LOW);
  }
  else{
    for (int led : leds) digitalWrite(led,HIGH);
  }

}
