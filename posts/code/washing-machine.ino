// Washing Machine Controller
// Arduino UNO
const int buttonPin = 2;   // mode-select / start button (INPUT_PULLUP)
const int washLED   = 5;   // green LED  - WASH indicator
const int rinseLED  = 6;   // green LED  - RINSE indicator
const int spinLED   = 7;   // red LED    - SPIN indicator
const int relayPin  = 8;   // relay IN   - switches motor power
const int numModes = 3;
// Index:                     0        1         2
// Mode:                   Quick    Normal    Heavy
unsigned long washTime[numModes]  = {5000, 8000, 12000};
unsigned long rinseTime[numModes] = {3000, 5000, 6000};
unsigned long spinTime[numModes]  = {3000, 5000, 6000};
const char* modeName[numModes] = {"QUICK WASH", "NORMAL WASH", "HEAVY WASH"};
int currentMode = 0;
const unsigned long longPressTime = 1500; // ms held to confirm & start
void allOff() {
  digitalWrite(washLED, LOW);
  digitalWrite(rinseLED, LOW);
  digitalWrite(spinLED, LOW);
  digitalWrite(relayPin, LOW);
}
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(washLED, OUTPUT);
  pinMode(rinseLED, OUTPUT);
  pinMode(spinLED, OUTPUT);
  pinMode(relayPin, OUTPUT);
  allOff();
  Serial.begin(9600);
  Serial.print("Selected mode: ");
  Serial.println(modeName[currentMode]);
}
void runCycle() {
  Serial.print("Starting cycle: ");
  Serial.println(modeName[currentMode]);
  // Washing
  Serial.println("WASHING");
  digitalWrite(washLED, HIGH);
  digitalWrite(relayPin, HIGH);          // motor ON
  delay(washTime[currentMode]);
  digitalWrite(washLED, LOW);
  // Rinsing
  Serial.println("RINSING");
  digitalWrite(rinseLED, HIGH);
  delay(rinseTime[currentMode]);         // motor stays ON
  digitalWrite(rinseLED, LOW);
  // Spinning
  Serial.println("SPINNING");
  digitalWrite(spinLED, HIGH);
  delay(spinTime[currentMode]);          // motor stays ON
  digitalWrite(spinLED, LOW);
  digitalWrite(relayPin, LOW);           // motor OFF
  // Cycle complete: blink all three LEDs together
  Serial.println("CYCLE COMPLETE");
  for (int i = 0; i < 3; i++) {
    digitalWrite(washLED, HIGH);
    digitalWrite(rinseLED, HIGH);
    digitalWrite(spinLED, HIGH);
    delay(200);
    digitalWrite(washLED, LOW);
    digitalWrite(rinseLED, LOW);
    digitalWrite(spinLED, LOW);
    delay(200);
  }
}
void loop() {
  if (digitalRead(buttonPin) == LOW) {          // button pressed
    unsigned long pressStart = millis();
    while (digitalRead(buttonPin) == LOW) {
      if (millis() - pressStart >= longPressTime) {
        while (digitalRead(buttonPin) == LOW);  // wait for release
        runCycle();
        Serial.print("Selected mode: ");
        Serial.println(modeName[currentMode]);
        return;
      }
    }
    // Released before the long-press threshold: short press
    delay(30);                                  // simple debounce
    currentMode = (currentMode + 1) % numModes;
    Serial.print("Selected mode: ");
    Serial.println(modeName[currentMode]);
  }
}
