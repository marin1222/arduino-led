#include <Adafruit_NeoPixel.h>

#define LED_PIN 6
#define ROT_PIN 5
#define NUM 60

Adafruit_NeoPixel strip(NUM, LED_PIN, NEO_GRB + NEO_KHZ800);

char currentInput = '0';
char lastInput = '0';

unsigned long previousMillis = 0;
bool ledState = false;
const unsigned long interval = 200; // 赤点滅

// ========================
// 回転灯 1ステップ
// ========================
void stepRotateLamp() {
  digitalWrite(ROT_PIN, LOW);   // GNDに落とす
  delay(200);
  digitalWrite(ROT_PIN, HIGH);  // 開放
  delay(300);
}

// ========================
// LEDバー一括
// ========================
void setAll(uint32_t color) {
  for (int i = 0; i < NUM; i++) {
    strip.setPixelColor(i, color);
  }
  strip.show();
}

void setup() {
  pinMode(ROT_PIN, OUTPUT);
  digitalWrite(ROT_PIN, HIGH);   // 起動時 HIGH

  strip.begin();
  strip.show();

  Serial.begin(9600);
  Serial.println("1:青  2:黄  3:回転+赤点滅  q:終了");
}

void loop() {
  // ===== シリアル入力 =====
  if (Serial.available() > 0) {
    char input = Serial.read();

    // ===== 終了処理 =====
    if (input == 'q') {
      if (currentInput == '3') {
        for (int i = 0; i < 3; i++) {
          stepRotateLamp();
        }
      }
      setAll(strip.Color(0, 0, 0));
      Serial.println("終了");
      while (1); // 停止
    }

    if (input == '1' || input == '2' || input == '3') {
      currentInput = input;

      // ===== モード遷移時の回転灯制御 =====
      if (lastInput != currentInput) {

        // 1or2 → 3
        if ((lastInput == '1' || lastInput == '2') && currentInput == '3') {
          stepRotateLamp();
        }

        // 起動 → 3
        if (lastInput == '0' && currentInput == '3') {
          stepRotateLamp();
        }

        // 3 → 1or2
        if (lastInput == '3' && (currentInput == '1' || currentInput == '2')) {
          for (int i = 0; i < 3; i++) {
            stepRotateLamp();
          }
        }

        // ===== LED処理 =====
        if (currentInput == '1') {
          setAll(strip.Color(0, 0, 255));   // 青
        }

        if (currentInput == '2') {
          setAll(strip.Color(255, 255, 0)); // 黄
        }

        if (currentInput == '3') {
          previousMillis = millis();
          ledState = false;
        }

        lastInput = currentInput;
      }
    }
  }

  // ===== 3のときだけ赤点滅 =====
  if (currentInput == '3') {
    unsigned long now = millis();
    if (now - previousMillis >= interval) {
      previousMillis = now;
      ledState = !ledState;

      if (ledState)
        setAll(strip.Color(255, 0, 0));
      else
        setAll(0);
    }
  }
}