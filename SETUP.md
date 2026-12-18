# Differential-Drive HAL Firmware — Linux Mint Setup & CLI Guide

This repository uses **PlatformIO Core (CLI)** with compile-time dependency injection (`-D` build flags) so only the selected microcontroller, motor driver, communication protocol, and sensors are compiled into the final binary.

---

## 1. PlatformIO Core (CLI) Installation (Linux Mint)

Linux Mint requires `python3-venv` to create PlatformIO's isolated Python virtual environment.

1. **Install system dependencies:**
   ```bash
   sudo apt update
   sudo apt install -y python3-venv python3-pip curl
   ```

2. **Download and run the official PlatformIO installer:**
   ```bash
   curl -fsSL -o get-platformio.py https://githubusercontent.com
   python3 get-platformio.py
   rm get-platformio.py
   ```

3. **Add `pio` to your `PATH`:**
   ```bash
   echo 'export PATH="PATH:HOME/.platformio/penv/bin"' >> ~/.bashrc
   source ~/.bashrc
   ```

4. **Verify installation:**
   ```bash
   pio --version
   ```

---

## 2. USB Permissions (`udev` Rules & `dialout` Group)

Configure USB device rules to prevent `Permission denied: '/dev/ttyUSB0'` or `/dev/ttyACM0` errors when flashing boards.

1. **Install PlatformIO `udev` rules:**
   ```bash
   curl -fsSL https://githubusercontent.com | sudo tee /etc/udev/rules.d/99-platformio-udev.rules
   sudo udevadm control --reload-rules
   sudo udevadm trigger
   ```

2. **Add your user to the `dialout` and `plugdev` groups:**
   ```bash
   sudo usermod -aG dialout,plugdev \$USER
   ```
   > **Note:** Log out and log back in (or reboot) for group membership changes to take effect.

---

## 3. Available Build Environments

| Environment Name | Target MCU | Logic Level | Motor Driver | Comms Protocol | Sensors Included |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `uno_bt_l298n` *(default)* | Arduino Uno (ATmega328P) | 5V | L298N | Bluetooth (`SoftwareSerial` 9600) | MPU6050, HC-SR04 |
| `uno_bt_cytron` | Arduino Uno (ATmega328P) | 5V | Cytron MDD3A | Bluetooth (`SoftwareSerial` 9600) | MPU6050 |
| `pico_ros_l298n` | Raspberry Pi Pico (RP2040) | 3.3V | L298N | ROS (`rosserial` USB 115200) | MPU6050, HC-SR04 |
| `esp32_usb_cytron` | ESP32 DevKit | 3.3V | Cytron MDD3A | USB Serial (115200) | MPU6050, HC-SR04 |
| `stm32_bt_l298n` | STM32F103C8 (Blue Pill) | 3.3V | L298N | Bluetooth (`Serial1` 9600) | MPU6050, HC-SR04 |

---

## 4. Building, Flashing, and Monitoring via CLI

Run all commands from the repository root directory (`diff_drive_hal/`). The first build for any environment automatically downloads its required toolchain and libraries.

### Build Firmware
* **Build the default environment (`uno_bt_l298n`):**
  ```bash
  pio run
  ```
* **Build a specific target environment:**
  ```bash
  pio run -e uno_bt_cytron
  pio run -e pico_ros_l298n
  pio run -e esp32_usb_cytron
  pio run -e stm32_bt_l298n
  ```
* **Build all environments (CI/verification check):**
  ```bash
  pio run -e uno_bt_l298n -e uno_bt_cytron -e pico_ros_l298n -e esp32_usb_cytron -e stm32_bt_l298n
  ```

### Flash (Upload) to Microcontroller
```bash
# Example: Arduino Uno
pio run -e uno_bt_l298n -t upload

# Example: ESP32
pio run -e esp32_usb_cytron -t upload
```
> **Raspberry Pi Pico Note:** For the initial flash, hold the **BOOTSEL** button while plugging in the USB cable so it mounts as a USB mass-storage device.

### Serial Monitor
```bash
pio device monitor -b 115200
```
*(Press `Ctrl + C` to exit.)*

---

## 5. Quick CLI Cheat Sheet

| Task | Command |
| :--- | :--- |
| List connected serial devices/ports | `pio device list` |
| Compile specific environment | `pio run -e <env_name>` |
| Compile, upload, and immediately open serial monitor | `pio run -e <env_name> -t upload -t monitor` |
| Clean build artifacts | `pio run -t clean` |
| Update installed PlatformIO platforms & libraries | `pio pkg update` |

---

## 6. Hardware Wiring Safety Reminders

* **Arduino Uno (`5V`):** Use a `1kΩ / 2kΩ` voltage divider between Uno TX (`Pin 11`) and HC-05 RX (`3.3V`).
* **Raspberry Pi Pico & ESP32 (`3.3V`):** HC-SR04 `ECHO` outputs `5V`—use a `1kΩ / 2kΩ` voltage divider before connecting to `GP15` (Pico) or `GPIO 35` (ESP32).
* **STM32 Blue Pill (`3.3V`):** `PB12` and `PB13` are 5V-tolerant (`FT`) and safe for direct HC-SR04 connection.
