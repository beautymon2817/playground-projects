// Khai báo chân analog
const int potPin = A0;  // Chân kết nối với biến trở

void setup() {
  // Cài đặt giao tiếp Serial để hiển thị kết quả
  Serial.begin(9600);
}

void loop() {
  // Đọc giá trị từ biến trở
  int potValue = analogRead(potPin);

  // Hiển thị giá trị đọc được lên Serial Monitor
  Serial.print("Gia tri bien tro: ");
  Serial.println(potValue);

  // Đợi 200ms trước khi đọc lại
  delay(200);
}
