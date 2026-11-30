/*
 * ============================================================================
 *  ARDUINO UNO R3 (ATmega328P) PIN REFERENCE
 * ============================================================================
 *  Digital pins first (D0-D13), then analog pins (A0-A5).
 *
 *  PWM column:  YES = analogWrite() works on this pin (marked with ~ on board)
 *  Freq column: default PWM frequency
 * ============================================================================
 *
 *  DIGITAL PINS
 *  ----------------------------------------------------------------------------
 *  Pin  | PWM | Freq    | Timer  | Special function / notes
 *  -----+-----+---------+--------+---------------------------------------------
 *  D0   | no  |   --    |  --    | RX (serial in). Shared with USB. AVOID.
 *  D1   | no  |   --    |  --    | TX (serial out). Shared with USB. AVOID.
 *  D2   | no  |   --    |  --    | INT0 external interrupt. Good for encoders.
 *  D3   | YES | ~490 Hz | Timer2 | INT1 external interrupt. tone() conflicts.
 *  D4   | no  |   --    |  --    | General I/O.
 *  D5   | YES | ~980 Hz | Timer0 | BEST for motor PWM. Timer0 also runs millis().
 *  D6   | YES | ~980 Hz | Timer0 | BEST for motor PWM. Timer0 also runs millis().
 *  D7   | no  |   --    |  --    | General I/O.
 *  D8   | no  |   --    |  --    | General I/O.
 *  D9   | YES | ~490 Hz | Timer1 | 16-bit timer. Servo library disables PWM here.
 *  D10  | YES | ~490 Hz | Timer1 | SPI CS (SS). Servo library disables PWM here.
 *  D11  | YES | ~490 Hz | Timer2 | SPI COPI (MOSI). tone() conflicts.
 *  D12  | no  |   --    |  --    | SPI CIPO (MISO).
 *  D13  | no  |   --    |  --    | SPI SCK. Onboard LED, which loads the pin.
 *
 *  ANALOG PINS (10-bit ADC: analogRead() returns 0-1023)
 *  ----------------------------------------------------------------------------
 *  Pin  | Digital alias | PWM | Special function / notes
 *  -----+---------------+-----+-------------------------------------------------
 *  A0   | D14           | no  | Analog in OR digital I/O.
 *  A1   | D15           | no  | Analog in OR digital I/O.
 *  A2   | D16           | no  | Analog in OR digital I/O.
 *  A3   | D17           | no  | Analog in OR digital I/O.
 *  A4   | D18           | no  | I2C SDA. Analog in OR digital I/O.
 *  A5   | D19           | no  | I2C SCL. Analog in OR digital I/O.
 *
 *  DUAL-MODE PINS (one pin, more than one job)
 *  ----------------------------------------------------------------------------
 *  A0-A5   : analog input OR digital I/O (use pinMode / digitalWrite as D14-D19)
 *  A4, A5  : also the I2C bus (SDA, SCL), shared with any I2C device
 *  D10-D13 : also the SPI bus (CS, COPI, CIPO, SCK)
 *  D2, D3  : also external interrupts (INT0, INT1)
 *  D0, D1  : also the hardware serial port (USB upload and Serial Monitor)
 *
 *  BEST PINS FOR PWM
 *  ----------------------------------------------------------------------------
 *  1. D5, D6  : fastest default (~980 Hz), best fit for motor drivers.
 *               Do not change Timer0 settings: millis() and delay() use it.
 *  2. D9, D10 : Timer1 is 16-bit, so best for custom frequencies or fine
 *               resolution. Lost to PWM if you use the Servo library.
 *  3. D3, D11 : usable, but tone() uses Timer2 and breaks PWM on both.
 *               D11 is also SPI COPI.
 *  Not PWM    : D2, D4, D7, D8, D12, D13, A0-A5.
 *
 *  SUGGESTED ROVER ASSIGNMENT (Uno, differential drive)
 *  ----------------------------------------------------------------------------
 *  Motor PWM : D5 (left), D6 (right)
 *  Motor DIR : D4 (left), D7 (right)
 *  Encoders  : D2 (left, INT0), D3 (right, INT1)
 *  Line sens : A0, A1, A2
 * ============================================================================
 */

