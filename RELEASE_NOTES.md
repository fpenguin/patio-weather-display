# Patio Weather Display 1.0.35

This update targets intermittent horizontal lines near the edge of the Waveshare 7B display, seen around the settings icon, Midnight tick and advice banner with 180° rotation.

- The LCD pixel clock drops from 30.85 MHz to 28 MHz, giving the driver more time to refill its display buffers.
- LVGL now runs on the same processor core that initializes the RGB panel.
- The dashboard layout, pulsing time marker and saved settings format are unchanged.

The dashboard looked clean during a short hardware check. Long-term testing is still needed to confirm whether the lines recur.

## Which file to download

Use these files with the **Waveshare ESP32-S3-Touch-LCD-7B**.

| Use | Download |
| --- | --- |
| Update an existing installation and keep Wi-Fi and settings | [Application image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.35/patio_weather_display-1.0.35.bin). On this project's partition layout, write to the active app slot. Use **`0x30000`** for the default `ota_0`. If you switched slots, confirm the active partition first. |
| Set up a new board or restore its flash layout | [Merged image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.35/patio-weather-display-1.0.35-merged.bin) at **`0x0`**. This overwrites saved settings, including Wi-Fi credentials. |
| Get both images, flash instructions, screenshots, and notices | [Firmware ZIP](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.35/Patio-Weather-Display-1.0.35.zip). |

[SHA-256 checksums](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.35/SHA256SUMS.txt) · [Flash manifest](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.35/release-manifest.json) · [Build and test report](https://github.com/fpenguin/patio-weather-display/blob/v1.0.35/BUILD_REPORT.md)
