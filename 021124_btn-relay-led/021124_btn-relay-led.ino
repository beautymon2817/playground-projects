// YV
// Pin connected to the button
int current_state = 0;
bool isRunning = false;

void setup() {
  pinMode(9, INPUT);  // Button pin as input
  pinMode(10, OUTPUT); // Output for relay
  Serial.begin(9600);
}

void loop() {
  // Read the state of the button
  current_state = digitalRead(9);

  // If the button is pressed (HIGH)
  if (current_state == HIGH) {
    isRunning = !isRunning; // Toggle the state
    delay(200); // Debounce delay

    if (isRunning) {
      Serial.println("Start");
      digitalWrite(10, LOW); // Activate relay for the green LED (start state)
    } else {
      Serial.println("Stop");
      digitalWrite(10, HIGH); // Deactivate relay for the red LED (stop state)
    }

    // Wait until the button is released
    while (digitalRead(9) == HIGH) {
      // Do nothing, wait for the button release
    }
  }
}

// // THAY HAU
// bool start_stop = 0;

// void setup() {
//   pinMode(9, INPUT);
//   pinMode(10, OUTPUT);
//   Serial.begin(9600);
// }

// void loop() {
//   if (digitalRead(9) == 1) {
//     start_stop = !start_stop;
//     delay(200);
//   }

//   if (start_stop ==1) {
//     Serial.println("Start");
//     digitalWrite(10, LOW);
//   }
//   else {
//     Serial.println("Stop");
//     digitalWrite(10, HIGH);
//   }
// }