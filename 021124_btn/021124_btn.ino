// Pin connected to the button
int current_state = 0;
bool isRunning = false;

void setup() {
  pinMode(9, INPUT); // Button pin as input
  Serial.begin(9600);
}

void loop() {
  // Read the state of the button
  current_state = digitalRead(9);

  if (current_state == HIGH) {
    isRunning = !isRunning;
    Serial.println("Start");
    delay(200); // Debounce delay
  }

  else {
    Serial.println("Stop");
    }

  // Wait until the button is released
  while (digitalRead(9) == LOW) {
  // Do nothing
  }
}