// 4-Way Traffic Light
// Arduino UNO
int red[]    = {2, 5, 8, 11};
int yellow[] = {3, 6, 9, 12};
int green[]  = {4, 7, 10, 13};
void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(red[i], OUTPUT);
    pinMode(yellow[i], OUTPUT);
    pinMode(green[i], OUTPUT);
  }
  // Start with all red
  for (int i = 0; i < 4; i++) {
    digitalWrite(red[i], HIGH);
    digitalWrite(yellow[i], LOW);
    digitalWrite(green[i], LOW);
  }
}
void loop() {
  for (int road = 0; road < 4; road++) {
    // Make every road RED
    for (int i = 0; i < 4; i++) {
      digitalWrite(red[i], HIGH);
      digitalWrite(yellow[i], LOW);
      digitalWrite(green[i], LOW);
    }
    // Current road GREEN
    digitalWrite(red[road], LOW);
    digitalWrite(green[road], HIGH);
    delay(5000);
    // Current road YELLOW before switching back to RED
    digitalWrite(green[road], LOW);
    digitalWrite(yellow[road], HIGH);
    delay(2000);
    digitalWrite(yellow[road], LOW);
    digitalWrite(red[road], HIGH);
  }
}
