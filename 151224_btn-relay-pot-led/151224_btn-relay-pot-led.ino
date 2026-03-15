const int relayPin = 8;
const int buttonPin = 9;
const int potPin = A0; // Chân đọc biến trở
const int greenLedPin = 10;
const int redLedPin = 11;
int adcValue = 0;

void setup() {
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  adcValue = analogRead(potPin);

  if (adcValue < 1000) {
    while (adcValue <= 1500) {
      adcValue += 20; // Tăng giá trị ADC lên 20
      if (adcValue > 1500) {
        adcValue = 1500; // Đảm bảo không vượt quá 1500
      }
      // Bật LED đỏ, tắt LED xanh
      digitalWrite(redLedPin, HIGH);
      digitalWrite(greenLedPin, LOW);

      Serial.println(adcValue); // Gửi giá trị ADC lên máy tính
      delay(200);

      // Tắt cả hai LED sau mỗi bước
      digitalWrite(redLedPin, LOW);
      digitalWrite(greenLedPin, LOW);
      delay(200);
    }
  } else {
    while (adcValue >= 100) {
      adcValue -= 20; // Giảm giá trị ADC đi 20
      if (adcValue < 100) {
        adcValue = 100; // Đảm bảo không dưới 100
      }
      // Bật LED xanh, tắt LED đỏ
      digitalWrite(greenLedPin, HIGH);
      digitalWrite(redLedPin, LOW);

      Serial.println(adcValue); // Gửi giá trị ADC lên máy tính
      delay(200);

      // Tắt cả hai LED sau mỗi bước
      digitalWrite(redLedPin, LOW);
      digitalWrite(greenLedPin, LOW);
      delay(200);
    }
  }
}
