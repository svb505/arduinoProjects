#define FAR_DIST_MS 1000
#define AVG_DIST_MS 500
#define NEAR_DIST_MS 100

const int ledPin = 4;
const int TrigPin = 2;
const int EchoPin = 3;
const int buzzer = 7;
float cm;

void setup(){
  Serial.begin(9600);
  pinMode(TrigPin, OUTPUT);
  pinMode(EchoPin, INPUT);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
    digitalWrite(TrigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(TrigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(TrigPin, LOW);

    unsigned long duration = pulseIn(EchoPin, HIGH, 30000);

    if (duration == 0) cm = -1;
    else {
        cm = duration / 58.0;
        cm = int(cm * 100.0) / 100.0;
    }

    if (cm == -1 || cm > 15) {
        digitalWrite(ledPin, LOW);
        noTone(buzzer);
        return;
    }

    int interval;

    if (cm >= 10) interval = FAR_DIST_MS;
    else if (cm >= 6) interval = AVG_DIST_MS;
    else interval = NEAR_DIST_MS;

    digitalWrite(ledPin, HIGH);
    tone(buzzer, 200);
    delay(interval);

    digitalWrite(ledPin, LOW);
    noTone(buzzer);
    delay(interval);

    Serial.print("Distance = ");
    Serial.print(cm);
    Serial.println(" cm");
}