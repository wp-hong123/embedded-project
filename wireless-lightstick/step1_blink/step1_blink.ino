// 1단계: Blink - ESP32-C3 SuperMini 내장 LED 깜빡이기
// 보드 설정: ESP32C3 Dev Module, USB CDC On Boot: Enabled
//
// SuperMini의 파란 내장 LED는 GPIO8에 연결되어 있고,
// LOW를 주면 켜지고 HIGH를 주면 꺼진다 (반대로 동작하는 "액티브 로우").

const int LED_PIN = 8;        // 내장 LED 핀 번호
const int BLINK_MS = 500;     // 켜짐/꺼짐 유지 시간 (밀리초)

void setup() {
  Serial.begin(115200);       // 시리얼 모니터 속도도 115200으로 맞춘다
  pinMode(LED_PIN, OUTPUT);   // 이 핀을 "출력"으로 쓰겠다고 알려준다
  delay(1000);                // USB 연결이 잡힐 시간을 조금 준다
  Serial.println("Blink 시작!");
}

void loop() {
  digitalWrite(LED_PIN, LOW);   // LED 켜기 (액티브 로우)
  Serial.println("LED ON");
  delay(BLINK_MS);

  digitalWrite(LED_PIN, HIGH);  // LED 끄기
  Serial.println("LED OFF");
  delay(BLINK_MS);
}
