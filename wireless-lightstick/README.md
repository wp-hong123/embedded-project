# 무선 응원봉 (Wireless Lightstick)

리모컨의 버튼을 누르면 응원봉의 색이 무선으로 바뀌는 휴대형 LED 응원봉입니다. ESP32-C3 두 개가 공유기 없이 ESP-NOW로 직접 통신합니다.

<!-- 완성 사진 또는 짧은 영상 (제작 후 추가) -->

## 주요 기능

- 버튼을 누를 때마다 색 변경: 빨강 → 초록 → 파랑 → 흰색 → 꺼짐
- 3단 스위치로 모드 선택: 고정, 깜빡임, 무지개
- 버튼 입력부터 LED 반응까지 100ms 이하 목표
- LiPo 배터리 내장, USB-C 충전

## 시스템 구성

```mermaid
flowchart LR
  subgraph R[리모컨]
    SW1["SW1 버튼"] --> U1["U1 ESP32-C3"]
    SW2["SW2 모드 스위치"] --> U1
  end
  subgraph S[응원봉]
    USB["USB-C 5V"] --> M1["M1 TP4056 충전 모듈"]
    BT1["BT1 LiPo 1000mAh"] --> M1
    M1 --> SW3["SW3 전원 스위치"]
    SW3 --> U2["U2 ESP32-C3"]
    SW3 --> D1["D1 WS2812B 8구"]
    U2 --> D1
  end
  U1 -. ESP-NOW .-> U2
```

## 부품

| 번호 | 부품 | 수량 |
|---|---|---|
| U1, U2 | ESP32-C3 SuperMini | 2 |
| D1 | WS2812B 8구 LED 링 (3선 커넥터 전선 포함) | 1 |
| R1 | 저항 330Ω | 1 |
| C1 | 전해 커패시터 1000µF 16V | 1 |
| SW1 | 택트 스위치 12×12mm (캡 포함) | 1 |
| SW2 | 3단 락커 스위치 SPDT ON-OFF-ON | 1 |
| SW3 | 락커 스위치 SPST ON-OFF | 1 |
| BT1 | LiPo 603450 3.7V 1000mAh (보호회로 내장) | 1 |
| M1 | TP4056 USB-C 충전 모듈 (보호회로 포함) | 1 |

사양 상세는 [제품 기획서 6장](docs/product-spec.md#6-부품표bom)에 있습니다.

## 배선

| 기기 | 연결 | 보드 핀 |
|---|---|---|
| 리모컨 | SW1 → GND | GPIO 3 |
| 리모컨 | SW2 양쪽 단자, 가운데 단자 → GND | GPIO 5, GPIO 6 |
| 응원봉 | R1 330Ω → D1 DIN ([배선도](docs/images/step2_wiring.svg)) | GPIO 4 |
| 응원봉 | M1 OUT+ → SW3 → 보드 5V, D1 VDD (C1을 VDD-GND 사이에) | 5V |

핀 번호는 시제품 단계에서 확정합니다. 배선도 그림은 해당 단계에서 추가합니다.

> **안전**: LiPo 배터리 선은 한 가닥씩 자르고 바로 절연합니다. 두 선이 닿으면 단락으로 발열·발화할 수 있습니다. 연결 전 멀티미터로 극성(빨강 +, 검정 -)을 확인합니다.

## 코드 올리기

1. Arduino IDE 2 설치, 보드 매니저에서 `esp32`(Espressif Systems) 설치
2. 보드 `ESP32C3 Dev Module`, USB CDC On Boot `Enabled`
3. 각 단계 폴더의 `.ino` 파일을 열어 업로드

## 진행 상황

| 단계 | 내용 | 폴더 | 상태 |
|---|---|---|---|
| 0 | 부품 입고 검사 | - | 완료 |
| 1 | 개발 환경 + Blink | [step1_blink](step1_blink) | 완료 (보드 4개 모두 업로드·깜빡임 검사 통과) |
| 2 | LED 링 제어 | [step2_led_ring](step2_led_ring) | 진행 중 |
| 3 | ESP-NOW 송수신 | - | 예정 |
| 4 | 버튼 → 무선 색 변경 | - | 예정 |
| 5 | 모드 추가 | - | 예정 |
| 6 | 휴대형 전원 + 외함 | - | 예정 |

## 문제와 해결

단계를 진행하며 막혔던 문제와 해결 과정을 기록합니다.

| 단계 | 문제 | 원인 | 해결 |
|---|---|---|---|
| 1 | USB를 꽂아도 PC가 반응하지 않고 파란불과 빨간불만 켜짐 | ESP32 보드가 아니라 TP4056 충전 모듈을 꽂음 | ESP32-C3 SuperMini에 USB를 연결 |
| 1 | 보드 연결이 붙었다 끊겼다 반복 | 기존 펌웨어가 USB를 계속 재시작시키는 상태로 추정 | 업로드를 시작하니 멈춤. 계속되면 BOOT를 누른 채 RESET 후 업로드 |
| 1 | 업로드 오류 `This chip is ESP32-C3, not ESP32-S3` | IDE에서 보드를 ESP32-S3로 선택함 | 보드를 `ESP32C3 Dev Module`로 변경 |
| 1 | LED는 깜빡이는데 시리얼 모니터에 글자가 안 나옴 | USB CDC On Boot가 꺼져 있으면 `Serial`이 USB로 나가지 않음 | 도구 메뉴에서 USB CDC On Boot를 `Enabled`로 바꾸고 다시 업로드 |

## 문서

- [제품 기획서](docs/product-spec.md): 요구사항, 하드웨어·소프트웨어 사양, 전류 예산, 무선 메시지 형식, 검증 계획, 위험 관리

## 라이선스

MIT
