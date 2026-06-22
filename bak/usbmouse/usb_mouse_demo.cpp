#include <Arduino.h>
#include <Mouse.h>
#include "usb_mouse_demo.h"

// 防抖时间，单位毫秒。
// 由于机械按键按下和松开时会产生抖动，
// 需要等待一段时间确认按键状态已经稳定。
static constexpr unsigned long kDebounceTime = 50;

// 按键保持按下时鼠标移动的最小间隔，单位毫秒。
// 如果间隔太短，鼠标移动会太快；如果太长，移动会显得不灵敏。
static constexpr unsigned long kMoveInterval = 40;

// 状态 LED 引脚，用于指示鼠标移动事件。
static constexpr uint8_t kStatusLedPin = 13;
static bool ledState = false;

// 按键状态结构体：保存每个按键的引脚、移动方向、名称和防抖状态。
struct MouseButtonState {
  uint8_t pin;              // Arduino 数字引脚编号
  int8_t dx;                // 鼠标 X 方向移动量，正值向右，负值向左
  int8_t dy;                // 鼠标 Y 方向移动量，正值向下，负值向上
  const char *name;         // 方向名称，仅用于调试输出
  bool rawPressed;          // 原始读取到的按键状态（未防抖）
  bool stablePressed;       // 防抖后确认的稳定按键状态
  unsigned long lastChangeMs; // 原始状态最后一次变化的时间点
  unsigned long lastMoveMs;   // 最后一次移动鼠标时的时间点
};

// 4 个按键映射表，分别对应上、下、左、右移动。
// 这里使用 INPUT_PULLUP，因此按键按下时读到 LOW，松开时读到 HIGH。
static MouseButtonState kButtons[] = {
  {7,  0, -10, "UP",    false, false, 0, 0},
  {4,  0,  10, "DOWN",  false, false, 0, 0},
  {12, -10, 0, "LEFT",  false, false, 0, 0},
  {11, 10,  0, "RIGHT", false, false, 0, 0}
};

void usbMouseDemoSetup() {
  // 初始化按键输入引脚为上拉输入模式。
  // 这样按键未按下时为 HIGH，按下时为 LOW。
  for (auto &button : kButtons) {
    pinMode(button.pin, INPUT_PULLUP);
  }

  // 初始化 LED，并默认关闭。
  pinMode(kStatusLedPin, OUTPUT);
  digitalWrite(kStatusLedPin, LOW);

  // 启动 USB 鼠标库。
  Mouse.begin();
  delay(500); // 给 USB 初始化留出时间

  // 调试信息：确认按键映射。
  Serial.println("usbMouseDemo initialized");
  for (auto &button : kButtons) {
    Serial.print("button pin: ");
    Serial.print(button.pin);
    Serial.print(" -> ");
    Serial.println(button.name);
  }
}

void usbMouseDemoLoop() {
  unsigned long now = millis();

  for (auto &button : kButtons) {
    // 读取当前按键状态，按下时为 LOW。
    bool pressed = digitalRead(button.pin) == LOW;

    // 如果按键原始状态变化，记录变化时刻用于防抖判断。
    if (pressed != button.rawPressed) {
      button.rawPressed = pressed;
      button.lastChangeMs = now;
    }

    // 如果原始状态维持超过防抖时间，并且与稳定状态不同，则更新稳定状态。
    if (now - button.lastChangeMs > kDebounceTime && button.rawPressed != button.stablePressed) {
      button.stablePressed = button.rawPressed;
      Serial.print("pin ");
      Serial.print(button.pin);
      Serial.print(" stable state: ");
      Serial.println(button.stablePressed ? "PRESSED" : "RELEASED");
    }

    // 当按键稳定按下时，每隔 kMoveInterval 毫秒发送一次鼠标移动。
    // 这样可以实现按住按键持续移动的效果。
    if (button.stablePressed && now - button.lastMoveMs >= kMoveInterval) {
      button.lastMoveMs = now;
      Mouse.move(button.dx, button.dy, 0);

      // 切换状态 LED，便于观察按键是否正在触发移动。
      ledState = !ledState;
      digitalWrite(kStatusLedPin, ledState ? HIGH : LOW);
    }
  }
}
