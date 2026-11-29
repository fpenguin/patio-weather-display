# Patio Weather Display 1.0.32

Version 1.0.32 fixes communication with the Waveshare 7B backlight controller so idle shutoff and touch or proximity wake reliably change the physical backlight state.

## Changes since v1.0.31

- Backlight commands now use 100 kHz I²C transfers with a settling delay between writes. Startup explicitly restores the output latch, including after an ESP32 reset.
- Diagnostics read only the documented input register, avoiding changes to controller outputs. Serial diagnostics show backlight-enable state and proximity sensor status to help distinguish a missed range return from a backlight problem.
- A new regression suite exercises the production controller driver through repeated off/on cycles, deferred command handling and failed writes.
- The setup guide explains why the rear POWER, CHARGE and DONE LEDs remain on: these indicators have no software control connection.

Two consecutive presence wakes and a fully dark front panel were confirmed on hardware with the development build. This was a close-range test; detection at 1–2 m still depends on the sensor, target and lighting. The final versioned release image has identical loadable payloads apart from version, timestamps and ELF fingerprint; it was not separately flashed.

## Privacy and saved settings

Release files are generated from source and public defaults. They contain no personal Wi-Fi credentials, saved device settings, NVS backups, sensor logs or private captures. The first-boot location preset remains **Seoul City Hall, South Korea (37.566685, 126.978419)**.

Use the application image to update an existing installation while preserving its settings. The merged image is intended for initial setup and overwrites saved settings.

## Which file to download

For the **Waveshare ESP32-S3-Touch-LCD-7B**:

| Use | Download |
| --- | --- |
| Update an existing installation and keep Wi-Fi and settings | [Application image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.32/patio_weather_display-1.0.32.bin). On this project's partition layout, write to the active app slot: **`0x30000`** for the default `ota_0`. If you switched slots, confirm the active partition first. |
| Set up a new board or restore its flash layout | [Merged image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.32/patio-weather-display-1.0.32-merged.bin) at **`0x0`**. This overwrites saved settings, including Wi-Fi credentials. |
| Get both images, flash instructions, screenshots, and notices | [Firmware ZIP](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.32/Patio-Weather-Display-1.0.32.zip). |

[SHA-256 checksums](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.32/SHA256SUMS.txt) · [Flash manifest](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.32/release-manifest.json) · [Build and test report](https://github.com/fpenguin/patio-weather-display/blob/v1.0.32/BUILD_REPORT.md)

All eight host suites passed, including 41 core cases and the new backlight-controller suite. The ESP32-S3 firmware passed image, partition, compiler stack-frame and release-package checks. The final 1.0.32 image was not separately flashed to a physical board; hardware results above apply to the development build.
