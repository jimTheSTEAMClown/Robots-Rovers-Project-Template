/*
 * ============================================================================
 *  ARDUINO UNO R4 WiFi (RA4M1) PIN REFERENCE
 * ============================================================================
 *  Digital pins first (D0-D13), then analog pins (A0-A5).
 *  Source: Arduino datasheet ABX00087 and the UNO R4 WiFi cheat sheet.
 *
 *  KEY DIFFERENCES FROM THE UNO R3
 *  ----------------------------------------------------------------------------
 *  CPU         : 32-bit Arm Cortex-M4, 48 MHz (R3 was 8-bit AVR, 16 MHz)
 *  Logic level : 5 V on the RA4M1 header pins. ESP32-S3 side is 3.3 V.
 *  Pin current : 8 mA max per GPIO. Use a driver for motors, relays, servos.
 *  ADC         : up to 14-bit. Defaults to 10-bit (0-1023).
 *  DAC         : true 12-bit analog output on A0.
 *  Extras      : op-amp (A1-A3), CAN bus, Qwiic I2C (Wire1, 3.3 V),
 *                12x8 LED matrix, RTC, Wi-Fi and Bluetooth, USB-C.
 *
 *  DIGITAL PINS
 *  ----------------------------------------------------------------------------
 *  Pin  | PWM | Interrupt | Special function / notes
 *  -----+-----+-----------+---------------------------------------------------
 *  D0   | no  | no        | UART RX (Serial1).
 *  D1   | no  | no        | UART TX (Serial1).
 *  D2   | no  | YES       | External interrupt. Good for an encoder.
 *  D3   | YES | YES       | External interrupt. PWM timer GTIOC1A.
 *  D4   | no  | no        | General I/O. No shared function.
 *  D5   | YES | no        | PWM timer GTIOC0A. No shared function. BEST.
 *  D6   | YES | no        | PWM timer GTIOC3A. No shared function. BEST.
 *  D7   | no  | no        | General I/O. No shared function.
 *  D8   | no  | no        | General I/O. No shared function.
 *  D9   | YES | no        | PWM timer GTIOC7B. No shared function. BEST.
 *  D10  | YES | no        | SPI CS, CAN TX. PWM timer GTIOC2A.
 *  D11  | YES | no        | SPI COPI.
 *  D12  | no  | no        | SPI CIPO.
 *  D13  | no  | no        | SPI SCK, CAN RX, onboard LED (loads the pin).
 *
 *  ANALOG PINS
 *  ----------------------------------------------------------------------------
 *  Pin  | PWM | Special function / notes
 *  -----+-----+---------------------------------------------------------------
 *  A0   | no  | ADC input OR 12-bit DAC output (only true analog out).
 *  A1   | no  | ADC input OR op-amp positive input.
 *  A2   | no  | ADC input OR op-amp negative input.
 *  A3   | no  | ADC input OR op-amp output.
 *  A4   | no  | ADC input OR I2C SDA. No ADC use while the I2C bus is active.
 *  A5   | no  | ADC input OR I2C SCL. No ADC use while the I2C bus is active.
 *
 *  All of A0-A5 also work as digital I/O.
 *
 *  DUAL-MODE PINS (one pin, more than one job)
 *  ----------------------------------------------------------------------------
 *  A0      : ADC input OR DAC output
 *  A1-A3   : ADC input OR on-chip op-amp
 *  A4, A5  : ADC input OR main I2C bus (Wire). SDA/SCL pins near AREF are
 *            wired to the same bus.
 *  D10-D13 : SPI bus (CS, COPI, CIPO, SCK). The ICSP header carries SPI too.
 *  D10, D13: also CAN TX and RX (see CAUTION below).
 *  D2, D3  : external interrupts.
 *  D0, D1  : hardware UART.
 *
 *  BEST PINS FOR PWM
 *  ----------------------------------------------------------------------------
 *  PWM pins : D3, D5, D6, D9, D10, D11 (same six as the UNO R3).
 *  1. D5, D6, D9 : cleanest. No SPI, CAN, UART or interrupt role.
 *  2. D3         : works well, but it is an interrupt pin. Keep it free if you
 *                  need two encoder interrupts.
 *  3. D10, D11   : usable, but they are SPI pins. Avoid them if the rover
 *                  uses an SPI device (MCP3008 ADC, SD card).
 *  Not PWM      : D0, D1, D2, D4, D7, D8, D12, D13, A0-A5.
 *  PWM default is 8-bit (0-255). analogWriteResolution() allows up to 12-bit.
 *  Per-pin PWM frequency is not given in the datasheet. Measure it if your
 *  motor driver needs a specific frequency.
 *
 *  SUGGESTED ROVER ASSIGNMENT (R4 WiFi, differential drive)
 *  ----------------------------------------------------------------------------
 *  Motor PWM : D5 (left), D6 (right)
 *  Motor DIR : D4 (left), D7 (right)
 *  Encoders  : D2 (left), D3 (right)
 *  Line sens : A0, A1, A2
 *  This matches the UNO R3 assignment, so one pins.cpp works on both boards.
 *
 *  CAUTIONS
 *  ----------------------------------------------------------------------------
 *  - 8 mA per pin. Never drive a motor or relay straight from a pin.
 *  - Never connect ESP32-S3 header pins (3.3 V) to RA4M1 header pins (5 V).
 *  - Qwiic connector (Wire1) is 3.3 V. A4/A5 (Wire) are 5 V.
 *  - CAN: the datasheet feature list says D4/D5, but its pinout table shows
 *    D10 (TX) and D13 (RX). The UNO R4 Minima uses D4/D5. Check the full
 *    pinout PDF before wiring a CAN transceiver.
 * ============================================================================
 */

