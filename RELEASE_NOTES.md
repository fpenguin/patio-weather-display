# Patio Weather Display 1.0.34

**Feels like** now shares the largest type with the clock. The actual temperature and today's high and low sit beside it.

- A face and short label show air quality. Tap either to see the index, value, source and timestamps. Stale or unavailable readings show a grey refresh icon.
- Sunrise has three rays and sunset has a plain half-sun. Both show local times. The labels move to avoid nearby weather text and chart bars.
- The clock keeps its large digits at wider times, with a smaller AM or PM when needed.

[Rainy dashboard](https://github.com/fpenguin/patio-weather-display/blob/v1.0.34/screenshots/dashboard/rain.png) · [Air quality example](https://github.com/fpenguin/patio-weather-display/blob/v1.0.34/screenshots/dashboard/air-quality.png)

## Which file to download

Use these files with the **Waveshare ESP32-S3-Touch-LCD-7B**.

| Use | Download |
| --- | --- |
| Update an existing installation and keep Wi-Fi and settings | [Application image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.34/patio_weather_display-1.0.34.bin). On this project's partition layout, write to the active app slot. Use **`0x30000`** for the default `ota_0`. If you switched slots, confirm the active partition first. |
| Set up a new board or restore its flash layout | [Merged image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.34/patio-weather-display-1.0.34-merged.bin) at **`0x0`**. This overwrites saved settings, including Wi-Fi credentials. |
| Get both images, flash instructions, screenshots, and notices | [Firmware ZIP](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.34/Patio-Weather-Display-1.0.34.zip). |

[SHA-256 checksums](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.34/SHA256SUMS.txt) · [Flash manifest](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.34/release-manifest.json) · [Build and test report](https://github.com/fpenguin/patio-weather-display/blob/v1.0.34/BUILD_REPORT.md)
