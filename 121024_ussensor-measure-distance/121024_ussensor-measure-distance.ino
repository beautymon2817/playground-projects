float duration, distance;
unsigned long startTime, endTime;
const int trigPin = 9;
const int echoPin = 10;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Phát xung trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Chờ tín hiệu echo chuyển sang HIGH
  while (digitalRead(echoPin) == LOW) {
    startTime = micros();
  }

  // Chờ tín hiệu echo chuyển sang LOW
  while (digitalRead(echoPin) == HIGH) {
      endTime = micros();
  }

  // Tính thời gian
  duration = endTime - startTime;

  // Tính khoảng cách (cm)
  distance = (duration * 0.0343) / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(100); // Dừng 100ms trước khi đo lại
}