#define Trig 26
#define Echo 25



void setup() {
  Serial.begin(115200);
  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);
}

void loop() {
  digitalWrite(Trig, LOW);
  delayMicroseconds(2);
   digitalWrite(Trig, HIGH);
  delayMicroseconds(10);
   digitalWrite(Trig, LOW);
   int duration=pulseIn(Echo, HIGH);
  int distance=duration/58.00;
  Serial.println("distance: "+String(distance));
    delay(1000);
}
