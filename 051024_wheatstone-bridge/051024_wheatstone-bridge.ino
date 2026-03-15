int V_D_ADC = 0;
int V_C_ADC = 0;
const double V_ref = 5.0;
const int ADC_12bit = 1023;

void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
V_D_ADC = analogRead(A0);
V_C_ADC = analogRead(A1);
double V_D = V_ref* V_D_ADC/ADC_12bit;
double V_C = V_ref*V_C_ADC/ADC_12bit;

Serial.println(V_D - V_C);
delay(500);
}