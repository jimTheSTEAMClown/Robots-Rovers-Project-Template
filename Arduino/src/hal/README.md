# Arduino Pin Assignments

## Arduino Uno
Here's the Arduino Uno R3 (ATmega328P) pinout, digital pins first and then analog.

| Pin | Type | Dual-mode / special function | PWM | PWM notes |
|---|---|---|---|---|
| D0 | Digital | RX (serial in) | No | Avoid: shared with USB serial |
| D1 | Digital | TX (serial out) | No | Avoid: shared with USB serial |
| D2 | Digital | INT0 (external interrupt) | No | Good for encoders |
| D3 | Digital | INT1 (external interrupt) | ✅ Yes | About 490 Hz. Timer2, so `tone()` conflicts |
| D4 | Digital | General I/O | No | |
| D5 | Digital | General I/O | ✅ Yes | About 980 Hz. Timer0, which also drives `millis()` |
| D6 | Digital | General I/O | ✅ Yes | About 980 Hz. Timer0 |
| D7 | Digital | General I/O | No | |
| D8 | Digital | General I/O | No | |
| D9 | Digital | General I/O | ✅ Yes | About 490 Hz. Timer1 (16-bit). Servo library takes it |
| D10 | Digital | SPI SS | ✅ Yes | About 490 Hz. Timer1 (16-bit). Servo library takes it |
| D11 | Digital | SPI MOSI | ✅ Yes | About 490 Hz. Timer2, so `tone()` conflicts |
| D12 | Digital | SPI MISO | No | |
| D13 | Digital | SPI SCK, onboard LED | No | LED loads the pin slightly |
| A0 (D14) | Analog | Also digital I/O | No | 10-bit ADC (0–1023) |
| A1 (D15) | Analog | Also digital I/O | No | 10-bit ADC |
| A2 (D16) | Analog | Also digital I/O | No | 10-bit ADC |
| A3 (D17) | Analog | Also digital I/O | No | 10-bit ADC |
| A4 (D18) | Analog | I2C SDA, also digital I/O | No | Shared with I2C devices |
| A5 (D19) | Analog | I2C SCL, also digital I/O | No | Shared with I2C devices |

### Dual-mode pins

- **A0–A5** work as analog inputs or as normal digital pins (D14–D19). Use `pinMode()` and `digitalWrite()` with either name. None of them can do PWM.
- **A4 and A5** double as the I2C bus (SDA and SCL).
- **D10–D13** double as the SPI bus (SS, MOSI, MISO, SCK).
- **D0 and D1** are the hardware serial port, so using them can interfere with uploading and Serial Monitor.

### Best pins for PWM

- **Best all-around:** D5 and D6. They run at about 980 Hz, twice the others, which suits motor drivers. They share Timer0 with `millis()` and `delay()`, so don't change their timer settings.
- **Best for custom frequencies:** D9 and D10, because Timer1 is 16-bit. If you use the `Servo` library, PWM on these two is disabled.
- **Use with care:** D3 and D11 share Timer2 with `tone()`, and D11 is also SPI MOSI.
- **Not PWM:** D2, D4, D7, D8, D12, D13 and A0–A5.

### Note for the rover guide

***

## Arduino R4 WiFi Pin Reference

### What Changed From the UNO R3

The R4 WiFi keeps the UNO header layout, so shields and most wiring carry over. The chip underneath is different, and that changes several rules students learned on the R3.

| Feature | UNO R3 (ATmega328P) | UNO R4 WiFi (RA4M1) |
|---|---|---|
| CPU | 8-bit AVR, 16 MHz | 32-bit Arm Cortex-M4 with FPU, 48 MHz |
| Logic level | 5 V | 5 V on the RA4M1 header pins. The ESP32-S3 side is 3.3 V |
| Memory | 32 kB flash, 2 kB SRAM | 256 kB flash, 32 kB SRAM, 8 kB EEPROM |
| ADC | 10-bit | 14-bit capable. Defaults to 10-bit |
| True analog output | None | 12-bit DAC on A0 |
| Op-amp | None | Built-in, on A1, A2 and A3 |
| PWM pins | D3, D5, D6, D9, D10, D11 | Same six pins |
| Interrupt pins | D2, D3 | D2, D3 |
| Max current per GPIO | 20 mA recommended | 8 mA |
| CAN bus | None | Built in. External transceiver required |
| Second I2C bus | None | Qwiic connector (`Wire1`, 3.3 V) |
| Extras | None | Wi-Fi and Bluetooth (ESP32-S3), 12x8 LED matrix, RTC, USB-C |

The 8 mA limit matters most for rovers. Never drive motors, relays, servos or bright LEDs straight from a pin. Use a motor driver, transistor or MOSFET.

### Digital Pins (D0 to D13)

| Pin | PWM | Interrupt | Special function | Notes |
|---|---|---|---|---|
| D0 | No | No | UART RX (`Serial1`) | Hardware serial for external devices |
| D1 | No | No | UART TX (`Serial1`) | Hardware serial for external devices |
| D2 | No | Yes | External interrupt | Good for a wheel encoder |
| D3 | Yes | Yes | External interrupt | Timer GTIOC1A. Both PWM and interrupt |
| D4 | No | No | General I/O | Free of other functions |
| D5 | Yes | No | General I/O | Timer GTIOC0A. Free of other functions |
| D6 | Yes | No | General I/O | Timer GTIOC3A. Free of other functions |
| D7 | No | No | General I/O | Free of other functions |
| D8 | No | No | General I/O | Free of other functions |
| D9 | Yes | No | General I/O | Timer GTIOC7B. Free of other functions |
| D10 | Yes | No | SPI CS, CAN TX | Timer GTIOC2A. Shared with SPI and CAN |
| D11 | Yes | No | SPI COPI | Shared with SPI |
| D12 | No | No | SPI CIPO | Shared with SPI |
| D13 | No | No | SPI SCK, CAN RX, onboard LED | The LED loads the pin slightly |

### Analog Pins (A0 to A5)

| Pin | Special function | Notes |
|---|---|---|
| A0 | ADC input, 12-bit DAC output | Only pin with true analog output |
| A1 | ADC input, op-amp positive input | |
| A2 | ADC input, op-amp negative input | |
| A3 | ADC input, op-amp output | |
| A4 | ADC input, I2C SDA | Do not use as ADC while the I2C bus is active |
| A5 | ADC input, I2C SCL | Do not use as ADC while the I2C bus is active |

All six analog pins can also act as digital I/O. None of them are PWM pins. The ADC defaults to 10-bit (0 to 1023) for R3 compatibility. Call `analogReadResolution(14)` for the full range.

### Dual-Mode Pins

- **A0 to A5** work as analog inputs or digital pins.
- **A0** also outputs a true analog voltage through the DAC. Use `analogWriteResolution(12)` and `analogWrite(A0, value)`.
- **A1, A2, A3** connect to the on-chip op-amp.
- **A4 and A5** are the main I2C bus (`Wire`). The separate SDA and SCL pins near AREF connect to the same bus.
- **D10 to D13** are the SPI bus (CS, COPI, CIPO, SCK). The ICSP header carries the same SPI signals.
- **D10 and D13** are also the CAN bus pins (TX and RX) per the datasheet pinout table.
- **D2 and D3** are the documented external interrupt pins.
- **D0 and D1** are the hardware UART.

### Best Pins for PWM

The R4 WiFi has six PWM pins: D3, D5, D6, D9, D10 and D11. Arduino's cheat sheet lists D3, D5, D6, D9 and D10 as officially supported. Arduino's PWM support article and the datasheet also include D11.

Ranked by how few other jobs the pin has:

1. **D5, D6 and D9** are the cleanest choices. They have no SPI, CAN, UART or interrupt role. Use D5 and D6 for the two drive motors, the same as on the R3.
2. **D3** works well, but it is also an interrupt pin. If you need two encoder interrupts, keep D3 free for one of them.
3. **D10 and D11** work, but they are part of SPI, and D10 is also CAN TX. Avoid them if the rover uses an SPI device such as an MCP3008 ADC or an SD card.
4. **Not PWM:** D0, D1, D2, D4, D7, D8, D12, D13 and A0 to A5.

The R3 rule that D5 and D6 run at double frequency is not confirmed for the R4. The R4 uses different timers, and the datasheet gives no per-pin frequency. Measure with a logic analyzer if PWM frequency matters for your motor driver.

PWM resolution defaults to 8-bit (0 to 255), so existing `analogWrite()` code behaves the same. Call `analogWriteResolution()` for up to 12-bit.

### Cautions

- **Pin current:** each RA4M1 GPIO handles up to 8 mA. Use drivers for anything heavier.
- **3.3 V versus 5 V:** the ESP32-S3 runs at 3.3 V and the RA4M1 at 5 V. Never connect the ESP header pins to RA4M1 header pins. A logic-level translator joins the two chips inside the board.
- **Qwiic is 3.3 V:** the Qwiic connector (`Wire1`) is 3.3 V, while A4 and A5 (`Wire`) are 5 V.
- **Input voltage:** VIN accepts 6 to 24 V. Do not feed more than 5 V into the USB-C port.
- **CAN pin conflict in the datasheet:** the datasheet feature list says CAN is on D4 and D5, but its pinout table shows D10 (CAN TX) and D13 (CAN RX). The Minima uses D4 and D5. I used the pinout table. Check the [full pinout PDF](https://docs.arduino.cc/resources/pinouts/ABX00087-full-pinout.pdf) before wiring a CAN transceiver.

***
