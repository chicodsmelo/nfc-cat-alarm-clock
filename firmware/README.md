# Firmware

**Untested.** It has not been compiled or run on hardware yet.

## Setup
1. Install the Arduino IDE and Espressif's `esp32` boards package. Select **XIAO_ESP32C3**.
2. From the Library Manager install **Adafruit ST7735 and ST7789 Library** and **Adafruit GFX**.
3. Download [Seeed-Studio/PN532](https://github.com/Seeed-Studio/PN532) as a ZIP and add it with *Sketch > Include Library > Add .ZIP Library*.
4. Copy `nfc_alarm/secrets.example.h` to `nfc_alarm/secrets.h` and enter your Wi-Fi details.
5. Set the PN532 module to I2C (switch 1 ON, switch 2 OFF), then upload.

## Controls
| Button | Action (only when the alarm is not ringing) |
|---|---|
| SW1 | Alarm hour +1 |
| SW2 | Alarm minute +1 |
| SW3 | Alarm on/off |
| SW4 | Not used |

## Known limits
- If you solve the sum and never pick an option, the alarm rings again after 5 minutes.
- The phone and the clock must be on the same Wi-Fi network.
- The clock needs Wi-Fi at boot to get the time, and again to serve the quiz. If Wi-Fi drops while it rings, the only way to stop it is to unplug it.
- The page is plain HTTP on the local network. Each ring gets a new random token.
- The time zone is set to mainland Portugal.
