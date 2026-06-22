#include <Arduino.h>
#include <Keyboard.h>
#include "usb_keyboard_demo.h"

// 防抖时间，单位毫秒。
// 按键按下或松开时，至少要保持这个时间才认为状态稳定。
static constexpr unsigned long kDebounceTime = 50;

// 状态 LED 引脚，用于按键按下时切换状态显示。
static bool ledState = false;
static constexpr uint8_t kStatusLedPin = 13;

// 每个按键对应的结构体状态。
// rawPressed   - 当前读取到的原始按键电平状态（低电平表示按下）。
// stablePressed - 经过防抖确认后的稳定按键状态。
// lastChangeMs - 上一次原始按键状态发生变化的时间点。
struct ButtonState {
  uint8_t pin;
  char key;
  bool rawPressed;
  bool stablePressed;
  unsigned long lastChangeMs;
};

// 按键映射表：按键引脚与对应输出字符。
// 注意：这里采用 INPUT_PULLUP，因此按下为 LOW，松开为 HIGH。
static ButtonState kButtons[] = {
  {7,  'a', false, false, 0},  // D7_PE6
  {4,  'b', false, false, 0},  // D4_PD4
  {12, 'c', false, false, 0},  // IO12_PD6
  {11, 'd', false, false, 0}   // IO11_PB7
};

void usbKeyboardDemoSetup() {
  // 初始化每个按键输入引脚为上拉输入。
  for (auto &button : kButtons) {
    pinMode(button.pin, INPUT_PULLUP);
  }

  // 初始化状态灯引脚，并关闭 LED。
  pinMode(kStatusLedPin, OUTPUT);
  digitalWrite(kStatusLedPin, LOW);

  // 启动 USB 键盘库。
  Keyboard.begin();
  delay(500);
  Keyboard.releaseAll();  // 确保没有按键残留按下状态。

  // 打印调试信息，便于确认按键映射。
  Serial.println("usbKeyboardDemo initialized");
  for (auto &button : kButtons) {
    Serial.print("button pin: ");
    Serial.print(button.pin);
    Serial.print(" -> char: ");
    Serial.println(button.key);
  }
}

void usbKeyboardDemoLoop() {
  unsigned long now = millis();

  for (auto &button : kButtons) {
    // 读取单个按键状态。按下时为 LOW。
    bool pressed = digitalRead(button.pin) == LOW;

    // 如果原始读取状态发生变化，则记录变化时刻。
    if (pressed != button.rawPressed) {
      button.rawPressed = pressed;
      button.lastChangeMs = now;
    }

    // 如果原始状态保持超过防抖时间，并且与稳定状态不同，则更新稳定状态。
    if (now - button.lastChangeMs > kDebounceTime && button.rawPressed != button.stablePressed) {
      button.stablePressed = button.rawPressed;

      // 仅在稳定状态变化时打印一次日志。
      Serial.print("pin ");
      Serial.print(button.pin);
      Serial.print(" stable state: ");
      Serial.println(button.stablePressed ? "PRESSED" : "RELEASED");

      // 只有按下事件才发送字符，松开事件不发送。
      if (button.stablePressed) {
        Serial.print("send char ");
        Serial.println(button.key);

        // 发送 HID 键盘按键事件。
        Keyboard.press(button.key);
        delay(10);
        Keyboard.release(button.key);
        Keyboard.releaseAll();

        // 切换状态 LED，方便肉眼判断事件发生。
        ledState = !ledState;
        digitalWrite(kStatusLedPin, ledState ? HIGH : LOW);
      }
    }
  }
}
