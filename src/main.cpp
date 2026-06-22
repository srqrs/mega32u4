#include <Arduino.h>
#include <Wire.h>
#include "adc/lm35_demo.h"
// #include <U8g2lib.h>
// #include ".\oled\oled.h"
// #include ".\usbkey\usb_keyboard_demo.h"
// #include ".\usbmouse\usb_mouse_demo.h"

// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial1.begin(115200);
  // Wire.begin();
  // int result = myFunction(2, 3);
  pinMode(13, OUTPUT);   // 设置PC7(D13)为输出模式
  lm35DemoSetup();
  // oled_init();
  // usbKeyboardDemoSetup();
  // usbMouseDemoSetup();
  // 关键：设置I2C地址，0x3C屏幕用0x78，0x3D屏幕用0x7A
  // u8g2.setI2CAddress(0x78);
  // u8g2.begin();         // 初始化屏幕
  // u8g2.setFont(u8g2_font_ncenB08_tr);
  // u8g2.setContrast(255);
  // u8g2.clearBuffer();   // 清空显存
  // u8g2.drawStr(0, 15, "ATmega32U4 U8G2");
  // u8g2.drawStr(0, 30, "I2C OLED Demo");

  // u8g2.drawLine(0, 52, 127, 52);
  // u8g2.drawFrame(0, 0, 24, 14);

  // // u8g2.setFont(u8g2_font_wqy12_t_chinese1);
  // // u8g2.drawUTF8(0, 40, u8"srq测试中文显示");

  // u8g2.sendBuffer();

}

void loop() {
  // put your main code here, to run repeatedly:
  lm35DemoLoop();

  // Serial.println("hello world!");
  // Serial1.println("hello world form srq_m32u4!");
  // digitalWrite(13, HIGH);  // PC7输出高电平，LED点亮
  // delay(200);
  // digitalWrite(13, LOW);   // PC7输出低电平，LED熄灭
  // delay(200);  
  // usbKeyboardDemoLoop();
  // usbMouseDemoLoop();

  // delay(1000);
}

