#define TOUCH_SIG 8

int ledPin = 3;
boolean touched = false;

boolean get_touch(){
    boolean touch_stat = 0;
    touch_stat = digitalRead(TOUCH_SIG);
    return touch_stat;
}

void setup() {
  pinMode(TOUCH_SIG,INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  boolean touch_stat;

  touch_stat = get_touch();

  touched = touch_stat;

  if (touched) digitalWrite(ledPin,HIGH);
  else digitalWrite(ledPin, LOW);
}
