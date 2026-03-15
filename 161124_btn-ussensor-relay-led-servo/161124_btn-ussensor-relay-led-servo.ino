// Khai báo chân
#include <Servo.h>

const int relayPin = 7;
const int servoPin = 8;
const int buttonPin = 9;
const int redLedPin = 10;
const int greenLedPin = 11;
const int trigPin = 2;
const int echoPin = 3;

int buttonState = 0;
bool isRunning = false;

// Servo servoMain;
Servo myServo;

void setup() {
  pinMode(buttonPin, INPUT);      // Button để Start/Stop
  pinMode(greenLedPin, OUTPUT);   // LED xanh điều khiển bằng digital output
  pinMode(redLedPin, OUTPUT);     // LED đỏ điều khiển bằng digital output
  pinMode(trigPin, OUTPUT);       // Trig của cảm biến siêu âm
  pinMode(echoPin, INPUT);        // Echo của cảm biến siêu âm
  pinMode(relayPin, OUTPUT);      // Relay điều khiển nguồn servo

  // Khởi tạo servo và trạng thái ban đầu
  myServo.attach(servoPin);
  digitalWrite(relayPin, HIGH); // Tắt relay
  myServo.write(0);             // Servo đóng
  digitalWrite(redLedPin, LOW);
  digitalWrite(greenLedPin, LOW);

  // Serial.begin(9600);
}

void loop() {
  // Đọc trạng thái của button
  buttonState = digitalRead(buttonPin);

  // Kiểm tra nếu button được nhấn và thay đổi trạng thái
  if (buttonState == HIGH) {
    isRunning = !isRunning; // Thay đổi trạng thái
    // delay(200);
    Serial.println(isRunning ? "Start" : "Stop");
  }

  // Nếu hệ thống đang chạy
  if (isRunning) {
    float distance = measureDistance();

    if (distance >= 5.0) {
      digitalWrite(redLedPin, HIGH);  // Bật LED đỏ
      digitalWrite(greenLedPin, LOW); // Tắt LED xanh
      digitalWrite(relayPin, HIGH);   // Tắt relay
      myServo.write(0);               // Servo đóng
    } else {
      digitalWrite(redLedPin, LOW);     // Tắt LED đỏ
      digitalWrite(greenLedPin, HIGH);  // Bật LED xanh
      digitalWrite(relayPin, LOW);      // Bật relay
      myServo.write(180);               // Servo mở
    }
  } else {
    // Tắt toàn bộ khi hệ thống ngừng
    digitalWrite(redLedPin, LOW);
    digitalWrite(greenLedPin, LOW);
    digitalWrite(relayPin, HIGH); // Tắt relay
    myServo.write(0);           // Servo đóng
  }
  delay(100); // Nhỏ delay để tránh bounce nút nhấn
}

// Hàm đo khoảng cách bằng cảm biến siêu âm
float measureDistance() {
    // Gửi tín hiệu trigger cho cảm biến siêu âm
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Đo thời gian Echo pin nhận lại tín hiệu
    unsigned long startTime, endTime;
    while (digitalRead(echoPin) == LOW);  // Chờ tín hiệu Echo bắt đầu
    startTime = micros();

    while (digitalRead(echoPin) == HIGH); // Chờ tín hiệu Echo kết thúc
    endTime = micros();

    // Tính khoảng cách (cm)
    float duration = endTime - startTime;
    float distance = (duration * 0.0343) / 2;

    Serial.print("Khoảng cách: ");
    Serial.print(distance);
    Serial.println(" cm");
  return distance;
}


