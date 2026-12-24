// 2단계: LED 링 제어 - WS2812B 8구 LED 링 켜기
// 보드 설정: ESP32C3 Dev Module, USB CDC On Boot: Enabled
// 라이브러리: Adafruit NeoPixel (라이브러리 매니저에서 설치)
//
// 배선: 보드 5V -> 링 5V(VDD), 보드 GND -> 링 GND,
//       보드 GPIO4 -> 330옴 저항 -> 링 DIN(데이터 입력)
//       1000uF 커패시터는 링의 5V와 GND 사이에 (긴 다리가 +)

#include <Adafruit_NeoPixel.h>

const int LED_PIN = 4;          // LED 데이터 핀
const int LED_COUNT = 8;        // 링에 달린 LED 개수
const int BRIGHTNESS = 77;      // 0~255 중 77 = 약 30%
const int STEP_MS = 1000;       // 색 하나를 보여 주는 시간

// 링 하나를 나타내는 객체. NEO_GRB는 WS2812B의 색 순서(초록, 빨강, 파랑)
Adafruit_NeoPixel ring(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// 응원봉에서 쓸 색 5가지 (빨강, 초록, 파랑, 흰색, 꺼짐)
const uint32_t COLORS[] = {
  Adafruit_NeoPixel::Color(255, 0, 0),
  Adafruit_NeoPixel::Color(0, 255, 0),
  Adafruit_NeoPixel::Color(0, 0, 255),
  Adafruit_NeoPixel::Color(255, 255, 255),
  Adafruit_NeoPixel::Color(0, 0, 0),
};
const char* COLOR_NAMES[] = {"빨강", "초록", "파랑", "흰색", "꺼짐"};
const int COLOR_COUNT = sizeof(COLORS) / sizeof(COLORS[0]);

// 링 전체를 한 가지 색으로 칠한다
void fillRing(uint32_t color) {
  for (int i = 0; i < LED_COUNT; i++) {
    ring.setPixelColor(i, color);
  }
  ring.show();  // show()를 불러야 실제로 LED에 데이터가 전송된다
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("LED 링 시작!");

  ring.begin();
  ring.setBrightness(BRIGHTNESS);
  ring.clear();
  ring.show();

  // 점검: LED를 하나씩 차례로 켜서 8개가 모두 살아 있는지 확인
  for (int i = 0; i < LED_COUNT; i++) {
    ring.setPixelColor(i, Adafruit_NeoPixel::Color(255, 255, 255));
    ring.show();
    Serial.printf("LED %d 켜짐\n", i);
    delay(150);
  }
  delay(500);
  ring.clear();
  ring.show();
}

void loop() {
  for (int c = 0; c < COLOR_COUNT; c++) {
    fillRing(COLORS[c]);
    Serial.printf("색: %s\n", COLOR_NAMES[c]);
    delay(STEP_MS);
  }
}
