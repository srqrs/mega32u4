# ATmega32U4 自制板 PlatformIO 工程
自定义 srq_m32u4 硬件，集成OLED显示、USB键鼠HID、ADC采集测试Demo

## 硬件信息
- 主控：ATmega32U4 16MHz
- I2C外设：SSD1306 128*64 OLED
- USB功能：Keyboard / Mouse 模拟键鼠
- 原理图：`schematic/SCH_Schematic1_2026-06-20.pdf`

## 工程结构

```
MEGA32U4/
├─ boards/ # 自定义板卡 json 配置
├─ variants/ # 自定义引脚 pins_arduino.h
├─ src/
│ ├─ main.cpp # 主程序入口
│ └─ adc/ # ADC 采集测试代码
├─ schematic/ # 硬件原理图 PDF
├─ platformio.ini # PlatformIO 编译配置
└─ .gitignore # Git 过滤缓存 / 编译文件
```
## 依赖库
platformio.ini 内置依赖：
1. olikraus/U8g2 — OLED屏幕驱动
2. arduino-libraries/Mouse / Keyboard — USB键鼠
3. Adafruit SSD1306 GFX（备用彩屏库）

## 编译&上传
1. VSCode打开本工程
2. 切换环境 `mega32u4`
3. 点击PlatformIO → Upload 烧录固件
4. ISP可烧录 Caterina-Micro.hex 引导程序

## 功能演示
- U8G2 OLED中英文字符、线条、计数器动画
- USB自动鼠标移动、键盘文本输出
- ADC电压采集测试