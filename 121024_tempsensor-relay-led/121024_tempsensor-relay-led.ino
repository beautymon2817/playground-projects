#include <DHT.h>

// Khai báo cảm biến DHT
const int DHTPIN = 9;
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);


const int RELAY_PIN = 8;
float setPoint = 27.0;

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay tắt (tắt LED)
}

void loop() {  
  float actualTemp = dht.readTemperature();  // Dùng hàm có sẵn của thư viện

  if (isnan(actualTemp)) {  // Kiểm tra nếu giá trị nhiệt độ không hợp lệ (do nối nhầm dây data,...)
    Serial.println("Không thể đọc được nhiệt độ!");
  } else {
    Serial.print("Actual temperature: ");
    Serial.println(actualTemp);

    if (actualTemp < setPoint) {
      digitalWrite(RELAY_PIN, LOW); // Relay bật (bật LED)
      // Serial.println("Relay: ON");
    } else {
      digitalWrite(RELAY_PIN, HIGH);  // Relay tắt (tắt LED)
      // Serial.println("Relay: OFF");
    }
  }

  delay(1000); // Đợi 1 giây để tránh đọc liên tục
}