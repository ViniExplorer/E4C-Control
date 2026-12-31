# ESP32 Demos Setup and Execution Guide

This guide walks through setting up the development environment, opening, building, and flashing the ESP32 demo projects found in this repository.

---

## High-Level Workflow
1. **Clone/Pull the GitHub repository**
2. **Install PlatformIO IDE extension in VS Code**
3. **Open a demo project**
4. **Build the firmware and Upload to the ESP32 board**

---

## Prerequisites

- **VS Code**: [Visual Studio Code](https://code.visualstudio.com/) installed.
- **Git**: [Git for Windows/macOS/Linux](https://git-scm.com/) installed.
- **ESP32 Board**: ESP32-D0WD-V3, Features: Wi-Fi, BT, Dual Core + LP Core, 240MHz. Any ESP32 with WiFi capability and similar specs should suffice.
- **USB Cable**: Micro-USB or USB-C data cable (ensure it supports data transfer, not power-only).
- **USB-UART Drivers**: If your computer does not recognize the ESP32 COM port, install the driver for your board's USB-to-Serial chip:
  - [Silicon Labs CP210x Driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
  - [WCH CH340 / CH341 Driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html)

---

## Step 1: Clone / Pull the Repository

If you haven't cloned the repository yet, open your terminal and run:

```bash
git clone https://github.com/ViniExplorer/E4C-Control.git
cd E4C-Control
```

If you already have the repository cloned, make sure you have the latest updates:

```bash
git pull origin main
```

---

## Step 2: Install PlatformIO IDE Extension in VS Code

1. Open **VS Code**.
2. Click on the **Extensions** icon on the left Activity Bar (or press `Ctrl+Shift+X` / `Cmd+Shift+X`).
3. Search for **PlatformIO IDE**.
4. Click **Install**.
5. Wait for PlatformIO to finish installing its core dependencies (a notification may appear in the bottom right corner).
6. Once installation completes, restart VS Code if prompted. You will see an **alien icon** on the left Activity Bar.

---

## Step 3: Open a Demo Project

Each demo inside `demos/` is a self-contained PlatformIO project with its own `platformio.ini`.

Available demos:
| Demo Folder | Description | Serial Baud Rate |
| :--- | :--- | :--- |
| `demos/bringup` | PZEM-017 RS485/Modbus communication test (Voltage, Current, Power on GPIO 16/17) | `9600` |
| `demos/dht11_demo` | Temperature and humidity sensor reading using DHT11 (GPIO 15) | `9600` |
| `demos/WifiDemo` | ESP32 WiFi Access Point (`yourAP`) and LED web server controller | `115200` |

### Recommended Opening Method: Open the Specific Demo Folder
Because PlatformIO expects `platformio.ini` at the root of the workspace:
1. In VS Code, go to **File > Open Folder...** (`Ctrl+K Ctrl+O`).
2. Navigate into `E4C-Control/demos/` and select the demo folder you wish to run (e.g. `demos/bringup` or `demos/WifiDemo`).
3. Click **Select Folder**.

### Alternative Method: Open via PlatformIO Home
1. Open the main `E4C-Control` workspace in VS Code.
2. Click the **PlatformIO** icon (alien head) on the left sidebar.
3. Under **Quick Access**, select **PIO Home > Open**.
4. In PIO Home, click **Projects** > **Add Existing**.
5. Browse and select the specific demo subfolder (e.g. `E4C-Control/demos/bringup`).

---

## Step 4: Build and Upload to the ESP32

1. **Connect your ESP32 board** to your computer via USB.
2. Verify the board is detected:
   - PlatformIO will automatically search for the active COM port.
   - You can verify connected ports under **PlatformIO sidebar > Quick Access > Devices**.
3. **Build the project**:
   - Click the **Checkmark icon (✓)** in the bottom blue status bar, OR
   - Open the **PlatformIO** sidebar > `nodemcu-32s` > **General** > **Build**.
   - PlatformIO will download board toolchains, required libraries, and compile the code.
4. **Upload firmware to ESP32**:
   - Click the **Right Arrow icon (→)** in the bottom status bar, OR
   - Open **PlatformIO** sidebar > `nodemcu-32s` > **General** > **Upload**.
   - *Note on ESP32 Uploading*: If the terminal shows `Connecting........_____.....`, press and hold the **BOOT** (or **IO0**) button on the ESP32 board until the flashing progress percentage begins, then release it.
5. **Open Serial Monitor**:
   - Click the **Plug icon (🔌)** in the bottom status bar, OR
   - Open **PlatformIO** sidebar > `nodemcu-32s` > **General** > **Monitor**.
   - Make sure your serial monitor is running at the baud rate specified in the project's `platformio.ini` (`115200` or `9600`).

---

## Serial Baud Rates & Troubleshooting

### What is Baud Rate?
The baud rate defines the communication speed (bits per second) between the ESP32 and your computer over the USB-to-UART serial interface. If the baud rate configured in your code does not exactly match the baud rate configured in PlatformIO's Serial Monitor, the data is sampled incorrectly, resulting in "garbage" characters (e.g. ``, `??`, inverted question marks, or random symbols).

### Current Baud Rates in Demos
- **`demos/bringup`**: `9600` baud
- **`demos/dht11_demo`**: `9600` baud
- **`demos/WifiDemo`**: `115200` baud

> [!NOTE]
> The ESP32's built-in ROM bootloader outputs reset and boot messages at **115200** baud by default. If your sketch runs at `9600` baud, you may see a brief burst of garbled characters when the board powers up before your code's clean 9600 baud output begins. This is normal.

---

### How to Change the Baud Rate in Code (`Serial.begin`)

To change the baud rate of your ESP32 application:

1. Open `src/main.cpp` of your project.
2. Inside `void setup()`, locate the `Serial.begin(...)` line:
   ```cpp
   void setup() {
     // Change the value (e.g. from 9600 to 115200)
     Serial.begin(115200);
     delay(1000); // Optional: small delay to let serial stabilize
     // ...
   }
   ```
3. **Important**: Whenever you modify `Serial.begin(...)` in `main.cpp`, you must **re-build and re-upload** the firmware to the ESP32.

---

### How to Update PlatformIO's Serial Monitor Speed

PlatformIO must be told what speed to listen at. If unspecified, PlatformIO defaults to `9600` baud.

1. Open `platformio.ini` in the root of your demo project.
2. Add or update the `monitor_speed` setting under the environment section:
   ```ini
   [env:nodemcu-32s]
   platform = espressif32
   board = nodemcu-32s
   framework = arduino
   monitor_speed = 115200   ; <-- Must match Serial.begin(...) in main.cpp
   ```
3. Save `platformio.ini`.
4. Close the current Serial Monitor (click the trash can icon in the terminal panel) and click the **Serial Monitor icon (🔌)** again to reopen it with the new speed.

---

### Baud Rate Troubleshooting Checklist

| Symptom | Cause | Solution |
| :--- | :--- | :--- |
| **Garbage / unreadable symbols (``, ``)** | Mismatch between `Serial.begin(...)` and `monitor_speed` | Verify that the number in `Serial.begin(...)` in `src/main.cpp` is identical to `monitor_speed` in `platformio.ini`. |
| **Garbage symbols only at initial power-on / reset** | ESP32 hardware ROM bootloader outputs at `115200` baud | Normal behavior if your sketch uses `9600` baud. To eliminate it, change your sketch and `platformio.ini` both to `115200`. |
| **Blank Serial Monitor / No output** | Code hasn't run, wrong port, or wrong baud rate | 1. Press the physical **EN** (or **RST**) button on the ESP32 to restart execution.<br>2. Check that the ESP32 actually reaches `Serial.print` statements.<br>3. Ensure the Serial Monitor terminal is active. |
| **Changed `Serial.begin` but monitor still shows garbage** | Forgot to re-upload or old monitor terminal still open | 1. Click **Upload (→)** to flash the updated code.<br>2. Close the old Serial Monitor terminal and reopen it. |

---

## General Troubleshooting

- **COM Port not detected**:
  - Try a different USB cable (many cables are charge-only).
  - Check Windows Device Manager (under *Ports (COM & LPT)*) to confirm the driver (CP210x or CH340) is installed.
- **Failed to connect to ESP32 (`Timed out waiting for packet header`)**:
  - Hold the **BOOT** button on the ESP32 board when `Connecting...` appears in the terminal until writing starts.
  - You can also solder a 10µF capacitor between `EN` and `GND` pins for automatic reset if your dev board lacks it.
