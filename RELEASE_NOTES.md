# Patio Weather Display 1.0.33

The current-time triangle is easier to spot on the forecast timeline. Its centre fades between deep teal and bright cyan over four seconds while the white outline stays steady. The timeline now ends flush with the Midnight tick.

The pulse updates four times per second while visible. This reduces the display traffic that accompanied the faster prototype on the Waveshare 7B. The marker stops requesting redraws when the screen is fully shaded.

## Which file to download

For the **Waveshare ESP32-S3-Touch-LCD-7B**:

| Use | Download |
| --- | --- |
| Update an existing installation and keep Wi-Fi and settings | [Application image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.33/patio_weather_display-1.0.33.bin). On this project's partition layout, write to the active app slot: **`0x30000`** for the default `ota_0`. If you switched slots, confirm the active partition first. |
| Set up a new board or restore its flash layout | [Merged image](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.33/patio-weather-display-1.0.33-merged.bin) at **`0x0`**. This overwrites saved settings, including Wi-Fi credentials. |
| Get both images, flash instructions, screenshots, and notices | [Firmware ZIP](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.33/Patio-Weather-Display-1.0.33.zip). |

[SHA-256 checksums](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.33/SHA256SUMS.txt) · [Flash manifest](https://github.com/fpenguin/patio-weather-display/releases/download/v1.0.33/release-manifest.json) · [Build and test report](https://github.com/fpenguin/patio-weather-display/blob/v1.0.33/BUILD_REPORT.md)
