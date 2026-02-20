# Arduino Dual-Screen Bullet Hell Arcade

This project is a high-performance arcade game built for the Arduino platform. It leverages a dual-display setup—using an OLED for high-speed graphics and an LCD for status tracking—to create an immersive "cockpit" gaming experience.



## Core Features
* **Dual-Display Architecture:** Game rendering on a 128x64 OLED (I2C) and UI/Stats on a 1602 Character LCD (I2C).
* **Dynamic Difficulty Scaling:** As your score increases, bullet spawn rates and falling speeds automatically ramp up.
* **Non-Blocking Game Loop:** Runs at a stable 30 FPS using `millis()` timing, ensuring the joystick remains perfectly responsive.
* **Permanent High Scores:** Best scores are saved to the Arduino's internal EEPROM, persisting even after power loss.
* **Physical Status LEDs:** Dedicated Green (Alive) and Red (Game Over) LEDs for immediate player feedback.
* **Pause/Reset Logic:** Integrated joystick button (Z-axis) for toggling the pause menu and restarting the game.

## Hardware Requirements
* Arduino (Uno, Nano, or Mega)
* 128x64 I2C OLED (SSD1306)
* 1602 LCD with I2C Backpack
* Analog Joystick Module
* 1x Green LED & 1x Red LED (with 220Ω resistors)
* Breadboard and Jumper Wires

## Wiring Diagram (I2C Bus)

All I2C devices share the same Data (SDA) and Clock (SCL) rows on your breadboard.

| Component | Pin | Arduino Pin |
| :--- | :--- | :--- |
| **OLED & LCD** | SDA | A4 |
| **OLED & LCD** | SCL | A5 |
| **Joystick** | X-Axis | A0 |
| **Joystick** | Y-Axis | A1 |
| **Joystick** | Switch | D2 |
| **Green LED** | Anode (+) | D4 |
| **Red LED** | Anode (+) | D5 |



## Installation
1. Install the **Adafruit GFX**, **Adafruit SSD1306**, and **LiquidCrystal I2C** libraries via the Arduino Library Manager.
2. Ensure your LCD I2C address is correct (default is `0x27`; some backpacks use `0x3F`).
3. Connect components as per the wiring guide.
4. Upload the code and enjoy!

## Controls
* **Move:** Use the Joystick to dodge falling projectiles.
* **Pause:** Click the Joystick (Z-button) during gameplay.
* **Restart:** Click the Joystick after a Game Over.
