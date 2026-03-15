// YV
// Khai báo chân
const int buttonPin = 9;
const int relayPin = 10;
const int trigPin = 2;
const int echoPin = 3;

int buttonState = 0;
bool isRunning = false;

void setup() {
  pinMode(buttonPin, INPUT);    // Button để Start/Stop
  pinMode(relayPin, OUTPUT);    // Relay điều khiển LED
  pinMode(trigPin, OUTPUT);     // Trig của cảm biến siêu âm
  pinMode(echoPin, INPUT);      // Echo của cảm biến siêu âm
  Serial.begin(9600);
}

void loop() {
  // Đọc trạng thái của button
  buttonState = digitalRead(buttonPin);

  // Kiểm tra nếu button được nhấn và trạng thái thay đổi
  if (buttonState == HIGH) {
    isRunning = !isRunning;  // Thay đổi trạng thái
    delay(200);              // Debounce delay
    Serial.println(isRunning ? "Start" : "Stop");
  }

  // Nếu hệ thống đang chạy
  if (isRunning) {
    digitalWrite(relayPin, HIGH); // Tắt relay (LED xanh)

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

    // Kiểm tra khoảng cách và điều khiển relay
    if (distance >= 5) {
      digitalWrite(relayPin, HIGH); // Xa hơn 5cm => tắt relay (LED xanh)
    } else {
      digitalWrite(relayPin, LOW); // Gần hơn 5cm => bật relay (LED đỏ)
    }
    delay(500);
  } else {
    // Nếu hệ thống đang ở trạng thái stop
    digitalWrite(relayPin, LOW); // Relay tắt (dừng đo)   
  }
}
// ------------------------------------------------------------------
// // THAY HAU
// const int buttonPin = 9;
// const int relayPin = 10;
// const int trigPin = 2;
// const int echoPin = 3;

// bool start_stop = 0;

// void setup() {
//   pinMode(buttonPin, INPUT);
//   pinMode(relayPin, OUTPUT);
//   pinMode(trigPin, OUTPUT);
//   pinMode(echoPin, INPUT);
//   Serial.begin(9600);
// }

// void loop() {
//   // Kiểm tra button để chuyển trạng thái start/stop
//   if (digitalRead(buttonPin) == HIGH) {
//     start_stop = !start_stop;   // Đảo trạng thái start/stop
//     delay(200);                 // Debounce delay
//   }

//   // Nếu hệ thống đang ở trạng thái start
//   if (start_stop == 1) {
//     digitalWrite(relayPin, HIGH); // Relay bật (LED trạng thái bắt đầu)

//     // Gửi tín hiệu trigger cho cảm biến siêu âm
//     digitalWrite(trigPin, LOW);
//     delayMicroseconds(2);
//     digitalWrite(trigPin, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(trigPin, LOW);

//     // Đo thời gian phản hồi Echo
//     unsigned long startTime = micros();
//     while (digitalRead(echoPin) == LOW);   // Đợi cho đến khi Echo lên HIGH
//     startTime = micros();

//     while (digitalRead(echoPin) == HIGH);  // Đợi cho đến khi Echo trở về LOW
//     unsigned long endTime = micros();

//     // Tính toán khoảng cách
//     float duration = endTime - startTime;
//     float distance = (duration * 0.0343) / 2; // Đơn vị: cm

//     Serial.print("Khoảng cách: ");
//     Serial.print(distance);
//     Serial.println(" cm");

//     // Kiểm tra khoảng cách và điều khiển relay
//     if (distance < 5) {
//       digitalWrite(relayPin, LOW);  // Khoảng cách < 5 cm => bật relay (LED đỏ)
//     } else {
//       digitalWrite(relayPin, HIGH);   // Khoảng cách >= 5 cm => tắt relay (LED xanh)
//     }

//     delay(500);  // Delay để giảm tần suất đo
//   } else {
//     // Nếu hệ thống đang ở trạng thái stop
//     digitalWrite(relayPin, LOW); // Relay tắt (dừng đo)
//   }
// }