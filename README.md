# WiFi Signal Meter

A small ESP32 device for finding Wi-Fi dead spots. Carry it around and watch the signal strength live on your phone, with a graph of the last two minutes. The onboard LED blinks faster as the signal gets stronger, so you can also find good spots without looking at a screen.

![Dashboard screenshot](docs/screenshot.png)

## Features

- **Live dashboard** in any browser on the same network, updated every 2 seconds without reloading
- **Signal graph** of the last 2 minutes (60 readings)
- **Signal quality label**: Excellent, Good, Weak or Very weak
- **Start and stop the meter** from the page. While it is off, nothing is measured and the graph is hidden.
- **Optional LED indicator**: while the meter runs, the onboard LED blinks from once per second (weak) to ten times per second (strong)
- **Friendly address**: open `http://wifisignalmeter.local` instead of an IP address (mDNS)
- **Light and dark mode**, sized for phones

## Hardware

- An ESP32 development board with the original ESP32 chip (tested with an ESP32-D0WD)
- The onboard LED on GPIO 2. Some boards have no LED there, or use another pin. Change `ledPin` in `meter.cpp` if needed.
- A USB cable that carries data, not only power

No other parts are needed.

## Software

- Arduino IDE 2
- ESP32 Arduino core 3.x ("esp32" by Espressif Systems, installed from the Boards Manager)
- Libraries included with the core: `WiFi`, `WebServer`, `ESPmDNS`

## Setup

1. **Clone the repository into a folder named after the sketch.** The Arduino IDE requires the folder and the main `.ino` file to have the same name:

   ```bash
   git clone https://github.com/felixjunious/esp32-wifi-signal-meter.git esp_32_signal_meter
   ```

2. **Add your Wi-Fi details.** Copy the template and fill it in:

   ```bash
   cd esp_32_signal_meter
   cp secrets.h.example secrets.h
   ```

   `secrets.h` is listed in `.gitignore`, so it is never committed.

   The ESP32 only supports **2.4 GHz** networks. WPA2-Enterprise networks such as eduroam are not supported.

3. **Open `esp_32_signal_meter.ino`** in the Arduino IDE.

4. **Select the board and port:** *ESP32 Dev Module* and your board's serial port (for example `/dev/ttyUSB0` on Linux).

5. **Upload**, then open the Serial Monitor at **115200 baud** to see the IP address.

## Usage

Open one of these on a phone or computer connected to the same Wi-Fi:

- `http://wifisignalmeter.local`
- or the IP address printed in the Serial Monitor

Some Android browsers do not resolve `.local` names. Use the IP address there.

The meter starts switched off. Tap **Turn ON** to start measuring, and walk around while the graph fills. Tap **LED ON** if you also want the LED to blink with the signal. Tapping **Turn OFF** pauses measuring, turns the LED off and hides the graph. The readings are kept, so the graph comes back when you turn the meter on again.

### Reading the signal

| RSSI (dBm) | Quality |
|---|---|
| -50 or higher | Excellent |
| -67 to -51 | Good |
| -80 to -68 | Weak |
| Below -80 | Very weak |

RSSI values are negative. Closer to 0 means a stronger signal.

## HTTP endpoints

| Route | Method | Response |
|---|---|---|
| `/` | GET | The dashboard page |
| `/status` | GET | JSON, for example `{"meterOn": true, "ledEnabled": false, "rssi": -55}`. `rssi` is `null` while the meter is off |
| `/history` | GET | JSON array of up to 60 readings, oldest first, for example `[-55,-57,-59]`. No new readings are added while the meter is off |
| `/on` | GET | Starts the meter, then redirects to `/` |
| `/off` | GET | Pauses the meter, then redirects to `/` |
| `/led/on` | GET | Lets the LED blink while the meter runs, then redirects to `/` |
| `/led/off` | GET | Keeps the LED off, then redirects to `/` |

## Project structure

```
esp_32_signal_meter/
├── esp_32_signal_meter.ino   setup() and loop(): connects the modules
├── wifi_connect.h / .cpp     Connects to Wi-Fi and starts mDNS
├── web.h / .cpp              Web server and HTTP routes
├── meter.h / .cpp            Meter and LED state; blink speed from signal strength
├── history.h / .cpp          Ring buffer of the last 60 RSSI readings
├── index_html.h              Dashboard page (HTML, CSS, JavaScript)
├── secrets.h.example         Template for your Wi-Fi details
└── secrets.h                 Your Wi-Fi details (not committed)
```
