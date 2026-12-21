# Hardware Projects

A collection of the hardware projects I have made: microcontroller and single-board computer builds with sensors, displays, lights and sound. Each folder holds one project and its source code. This page lists the board, parts, wiring and setup for each project.

| Project | What it does | Board | Main parts |
| --- | --- | --- | --- |
| [Dinosaur Game](#dinosaur-game) | A side-scrolling jump game ("Paris Runner") on a 16x2 LCD | Arduino Uno | 16x2 I2C LCD, push button |
| [Lipgloss Detector](#lipgloss-detector) | A stand that glows and plays a chime when you put a lipgloss tube on it | Arduino Uno | HC-SR04 ultrasonic sensor, LED, buzzer |
| [Pixel Time Table](#pixel-time-table) | An 8x8 LED clock that shows a different animated icon for each part of the day | Arduino Uno | MAX7219 8x8 LED matrix |

## Getting started

Each project's section names the board it runs on, the libraries it needs and how to wire it. To build one:

1. Gather the parts and wire them as shown in the project's wiring table.
2. Install the tools and libraries for that board.
3. Upload or run the project's code on the board.

---

## Dinosaur Game

📁 [`dinosaur_game/paris_dino_game.ino`](dinosaur_game/paris_dino_game.ino)

An endless runner on a 16x2 character LCD. Paris runs along the bottom row, and you press the button to jump over the sticks and wipers coming toward Paris. You get a point for every obstacle you clear, and the game speeds up every 5 points. When you hit an obstacle, the screen shows your score and high score. Press the button to play again.

**Board:** Arduino Uno (or compatible), 5V. Upload the `.ino` sketch with the [Arduino IDE](https://www.arduino.cc/en/software).

**Parts**
- 16x2 LCD with an I2C backpack
- Push button
- Jumper wires

**Library:** `LiquidCrystal_I2C`

**Wiring**

| Component | Pin | Board pin |
| --- | --- | --- |
| LCD | VCC | 5V |
| LCD | GND | GND |
| LCD | SDA | A4 |
| LCD | SCL | A5 |
| Button | one leg | D2 |
| Button | other leg | GND |

The button uses the Arduino's internal pull-up resistor, so you don't need an external one.

**Tips**
- If the screen stays blank, change the I2C address in the sketch from `0x27` to `0x3F`. You can also turn the contrast screw on the back of the LCD.

---

## Lipgloss Detector

📁 [`lipgloss_detector/lipgloss_detector.ino`](lipgloss_detector/lipgloss_detector.ino)

A little stand for a lipgloss tube. When the stand is empty, the LED slowly "breathes" as if to say *put your lipgloss here*. When a tube is placed in front of the sensor, the LED fades up to a steady glow and a chime plays. When the tube is taken away, the LED goes back to breathing.

**Board:** Arduino Uno (or compatible), 5V. Upload the `.ino` sketch with the [Arduino IDE](https://www.arduino.cc/en/software).

**Parts**
- HC-SR04 ultrasonic distance sensor
- LED and a 220 Ω resistor
- Passive buzzer
- Jumper wires

**Library:** none

**Wiring**

| Component | Pin | Board pin |
| --- | --- | --- |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | Trig | D9 |
| HC-SR04 | Echo | D10 |
| Buzzer | + | D8 |
| Buzzer | − | GND |
| LED | anode (long leg), through the 220 Ω resistor | D6 (PWM) |
| LED | cathode (short leg) | GND |

**Settings you can change in the sketch**
- `SOUND`: picks the sound that plays: `0` silent, `1` ascending chime, `2` doorbell, `3` two happy beeps, `4` sparkle, `5` siren sweep.
- `MIN_CM` / `MAX_CM`: the distance range (in cm) where a tube counts as present.
- `PULSE_PERIOD_MS`, `PULSE_MIN`, `PULSE_MAX`: the speed and brightness of the breathing light.
- `DEBUG`: set to `true` to print every distance reading in the Serial Monitor (9600 baud). This helps when you are tuning `MIN_CM` and `MAX_CM`.

---

## Pixel Time Table

📁 [`pixel_time_table/pixel_day_clock.ino`](pixel_time_table/pixel_day_clock.ino)

An 8x8 LED matrix that shows Paris's day as a small two-frame animation:

| Time | Icon |
| --- | --- |
| 7 AM – 11 AM | ☕ Coffee |
| 11 AM – 4 PM | 🥣 Food bowl |
| 4 PM – 8 PM | 🐕 Paris walk |
| 8 PM – 7 AM | 🌙 Moon (shown dimmer at night) |

**Board:** Arduino Uno (or compatible), 5V. Upload the `.ino` sketch with the [Arduino IDE](https://www.arduino.cc/en/software).

**Parts**
- 8x8 LED matrix module with a MAX7219 driver
- Jumper wires

**Library:** `LedControl`

**Wiring**

| Component | Pin | Board pin |
| --- | --- | --- |
| MAX7219 | VCC | 5V |
| MAX7219 | GND | GND |
| MAX7219 | DIN | D11 |
| MAX7219 | CS | D10 |
| MAX7219 | CLK | D13 |

**Settings you can change in the sketch**
- `startHour`: set this to the current hour (0–23) before you upload, for example `18` for 6 PM. The board has no real-time clock, so it counts forward from this hour and starts over from it whenever it loses power or resets.
- `DEMO_MODE`: when `true`, the display cycles through all four icons every 5 seconds so you can preview them. Set it to `false` to follow the actual time of day.
