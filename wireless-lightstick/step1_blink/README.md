# 1단계: Blink

ESP32-C3 SuperMini의 내장 LED(GPIO 8)를 0.5초 간격으로 깜빡이고, 시리얼 모니터에 `LED ON / LED OFF`를 출력합니다.

## 배선

배선 없음. 보드를 USB-C 데이터 케이블로 PC에 연결합니다.

## 업로드

1. Arduino IDE 2에서 보드 매니저로 `esp32`(Espressif Systems) 설치
2. 도구 메뉴: 보드 `ESP32C3 Dev Module`, USB CDC On Boot `Enabled`, 포트 선택
3. `step1_blink.ino` 업로드, 시리얼 모니터 115200

## 문제 해결

| 증상 | 해결 |
|---|---|
| 포트가 안 보임 | 충전 전용 케이블인지 확인, 데이터 케이블로 교체 |
| 업로드 중 연결 실패 | BOOT 버튼을 누른 채 RESET을 눌렀다 떼고, BOOT를 뗀 뒤 다시 업로드 |
| 시리얼 모니터가 비어 있음 | USB CDC On Boot가 `Enabled`인지 확인 |
