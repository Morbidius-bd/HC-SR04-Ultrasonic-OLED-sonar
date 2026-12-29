# Arduino Ultrasonic OLED Sonar Station

A real-time, self-contained embedded sonar system built with an **Arduino Uno**, an **HC-SR04 Ultrasonic Sensor**, a **Servo Motor**, and an **SSD1306 OLED Display**.

Live Circuit Simulation: [https://wokwi.com/projects/484786630606614529](url)

## How It Works
* **Continuous Servo Sweep**: Sweeps the ultrasonic sensor back and forth across a `15°` to `165°` arc (`Pin 11`).
* **Time-of-Flight Distance Sensing**: Fires `10µs` acoustic pulses (`Pin 9`) and measures echo return time (`Pin 10`) to calculate target distance in centimeters (`duration * 0.034 / 2`).
* **Real-Time OLED Radar Rendering**: Uses `Adafruit_GFX` and `Adafruit_SSD1306` over I2C (`Pins A4 & A5`) to render concentric range rings, the live sweeping beam, real-time target blips within `40 cm`, and live angle/distance telemetry.

## Hardware Wiring

| Component | Pin | Arduino Uno Pin |
| :--- | :--- | :--- |
| **HC-SR04 Ultrasonic** | `VCC` / `GND` | `5V` / `GND` |
| | `TRIG` / `ECHO` | `9` / `10` |
| **Servo Motor** | `VCC` / `GND` | `5V` / `GND` |
| | `PWM` | `11` |
| **SSD1306 OLED (128x64)** | `VCC` / `GND` | `5V` / `GND` |
| | `SDA` / `SCL` | `A4` / `A5` |

## Project Files
* `sketch.ino` — Embedded C++ firmware controlling the servo sweep, ultrasonic ranging, and OLED graphics rendering.
* `diagram.json` — Wokwi circuit schematic and wiring configuration.

## How to Run
1. Open [https://wokwi.com/projects/484786630606614529](url) and click **Start Simulation**.
2. Click on the **HC-SR04 Ultrasonic Sensor** and drag the distance slider below `40 cm` to plot real-time target dots on the OLED screen.

# Problems I faced

1. I had to watch many youtube tutorials to even know in which direction I wanted to go with this project. As there are many variations and things I desired to incorporate that were too much of a pain.
   
2. Since I do not have any material, I was very irritated that I couldn't do a simple sonar such as in some of the videos I saw, I had to settle for a prototype that has way more code but at least most of the variables and steps I know what they are and their role in the code. My back and forth with AI just to find an alternative where I could do a functioning sonar using Processing UI was too long and I would have used way too much AI and not understand nearly enough of what my code does. But also thanks to AI I hae thorough comments of what each line does so it sticks

3. I have to get used to making comments. 
