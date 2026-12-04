# GameSquare
A portable gaming device!

![The GameSquare!](Assets/IMG_0616.JPG)

The OLED displays the games (duh), you input via the KY023, the passive buzzer gives you sound effects, and the switch acts as a mute switch. Unfortunately, the SD card does not work at the moment, but I will get it working in a future revision. 

# ASSEMBLY

To assemble the GameSquare, you'll need:

| Part                  | Quantity | Cost  | Link                                                                                    |
| --------------------- | -------- | ----- | --------------------------------------------------------------------------------------- |
| Waveshare RP2040 Zero | 1        | $2.00 | https://www.amazon.com/Teyleten-Robot-Dual-axis-Controller-Raspberry/dp/B0CPFDKWZF      |
| 128x64 OLED           | 1        | $3.00 | https://www.amazon.com/Hosyond-Display-Self-Luminous-Compatible-Raspberry/dp/B09T6SJBV5 |
| Slide Switch          | 1        | $0.10 | amazon.com/Position-Breadboard-Electronic-Miniature-SlideSwitch/dp/B09R43HCY3           |
| Passive Buzzer        | 1        | $0.30 | https://www.amazon.com/Passive-Resistance-Electronic-Magnetic-Continuous/dp/B0F1KFHSNK  |
| KY023 Joystick        | 1        | $2.00 | https://www.amazon.com/Teyleten-Robot-Dual-axis-Controller-Raspberry/dp/B0CPFDKWZF      |

When wiring the parts together:

| Waveshare RP2040 Zero Pin | Part           | Part Pin |
| ------------------------- | -------------- | -------- |
| 0                         | KY023          | SW       |
| 1                         |                |          |
| 2                         |                |          |
| 3                         |                |          |
| 4                         |                |          |
| 5                         | Passive Buzzer | VCC      |
| 6                         |                |          |
| 7                         |                |          |
| 8                         | 128X64 OLED    | SDA      |
| 9                         | 128X64 OLED    | SCL      |
| 10                        |                |          |
| 11                        |                |          |
| 12                        |                |          |
| 13                        |                |          |
| 14                        | Mute Switch    | VCC      |
| 15                        |                |          |
| 26                        |                |          |
| 27                        | KY023          | VRX      |
| 28                        | KY023          | VRY      |
| 29                        |                |          |

Use the picture below for refrence.

![Wiring of the GameSquare](Assets/IMG_0617.JPG)

The full assembly should look like: 

![GameSquare Assembly](Assets/hi.png)

Download main.cpp and the SSD1306 drivers from the code folder, make a project with VS code's Pico extension, move the files into your project's folder, compile, and upload to the RP2040! Enjoy using your GameSquare!

# USE

Use the KY023 to control the games!

# AI USE

AI was used to debug.


