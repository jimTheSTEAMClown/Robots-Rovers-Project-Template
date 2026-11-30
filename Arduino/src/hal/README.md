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

The Mega example `pins.cpp` in the guide uses pin 2 for `MOTOR_LEFT_PWM`. That works on a Mega, but D2 has no PWM on an Uno. For a differential-drive rover on an Uno, use D5 and D6 for the two motor PWM pins. Put the direction pins on D4, D7 or D8, and keep the line sensors on A0–A2.

I can save this as a `.md` file for the repo, or add an Uno `pins.cpp` variant to the guide, if you'd like either.
