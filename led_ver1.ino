#include <Adafruit_NeoPixel.h>

#define PIN 6       // LEDデータ線の接続ピン
#define NUM 30      // LEDの数

Adafruit_NeoPixel strip(NUM, PIN, NEO_GRB + NEO_KHZ800);
char currentInput = '0'; // 現在の色番号
unsigned long previousMillis = 0;
bool ledState = false;
const long interval = 500; // 点滅間隔(ms)

void setup() {
  strip.begin();
  strip.show(); // 初期化で全消灯
  Serial.begin(9600);
  Serial.println("1~3の番号を入力してください:");
}

void loop() {
  // シリアル入力を読み込む
  if (Serial.available() > 0) {
    char input = Serial.read();
    if (input == '1' || input == '2' || input == '3') {
      currentInput = input;
      Serial.print("選択: ");
      Serial.println(input);
      // 3以外に切り替えた場合、LEDを常時点灯状態にする
      if(currentInput != '3') {
        for(int i=0; i<NUM; i++) {
          if(currentInput == '1') strip.setPixelColor(i, strip.Color(0,255,0));
          if(currentInput == '2') strip.setPixelColor(i, strip.Color(255,255,0));
        }
        strip.show();
      }
    } else {
      Serial.println("1~3の番号を入力してください");
    }
  }

  // 点滅処理（3が選択されている場合）
  if(currentInput == '3') {
    unsigned long currentMillis = millis();
    if(currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      ledState = !ledState;
      for(int i=0; i<NUM; i++) {
        if(ledState) strip.setPixelColor(i, strip.Color(255,0,0));
        else strip.setPixelColor(i, strip.Color(0,0,0));
      }
      strip.show();
    }
  }
}
