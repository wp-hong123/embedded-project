# 무선 응원봉 (Wireless Lightstick)

ESP32-C3 SuperMini, LED 링, ESP-NOW로 만드는 무선 응원봉입니다.
리모컨(송신기)의 버튼을 누르면 응원봉의 색이 무선으로 바뀝니다.

## 진행 단계

| 단계 | 내용 | 폴더 | 상태 |
|---|---|---|---|
| 0 | 부품 점검 | - | 진행 중 |
| 1 | 개발 환경 + Blink | [step1_blink](step1_blink) | 코드 준비 |
| 2 | LED 링 제어 | - | 예정 |
| 3 | ESP-NOW 송수신 | - | 예정 |
| 4 | 버튼 → 무선 색 변경 | - | 예정 |
| 5 | 모드 추가 (고정, 깜빡임, 무지개) | - | 예정 |
| 6 | 이동형 전원 + 케이스 | - | 예정 |

## 문서

- [제품 기획서](docs/product-spec.md): 요구사항, 시스템 구성, 하드웨어·소프트웨어 사양, 부품표, 일정, 검증 계획, 위험 관리

## 1단계: Blink

### 배선
배선 없음. 보드를 USB-C 케이블로 PC에 연결만 합니다.

```
[PC USB] ──USB-C 데이터 케이블── [ESP32-C3 SuperMini]
                                   └ 내장 파란 LED (GPIO8)
```

### Arduino IDE 설정
1. Arduino IDE 2.x 설치
2. 보드 매니저에서 `esp32` (Espressif Systems) 설치
3. 도구 메뉴
   - 보드: `ESP32C3 Dev Module`
   - USB CDC On Boot: `Enabled` (시리얼 모니터 출력에 필요)
   - 포트: 보드를 꽂았을 때 새로 생긴 COM 포트
4. `step1_blink.ino` 업로드, 시리얼 모니터 115200

### 업로드가 안 될 때
- 포트가 안 보이면: 케이블이 충전 전용인지 확인합니다.
- 업로드 중 연결 실패: BOOT 버튼을 누른 채 RESET을 눌렀다 떼고, BOOT를 뗀 뒤 다시 업로드합니다.
- 시리얼 모니터가 비어 있으면: USB CDC On Boot가 Enabled인지 확인합니다.

## 라이선스
MIT
