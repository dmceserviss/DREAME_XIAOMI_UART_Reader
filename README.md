# Robot Vacuum UART Log Reader Adapter (STM32 Blue Pill / Arduino)

A DIY UART adapter designed to read system and error logs through the service port on Xiaomi ecosystem robot vacuums (including **Dreame, Roborock, Mijia, Roidmi, and Viomi**). The hardware is built using an **STM32 Blue Pill** board and **Arduino**.

This tool helps diagnose hardware-level issues, such as faulty **DRAM chips** or boot loops, when the robot vacuum's buttons are blinking white and the device won't start.

---

## 🛠 Supported Brands
* Xiaomi
* Dreame
* Roborock
* Mijia
* Roidmi
* Viomi

---

## 📦 Hardware Required
* **STM32F103C8T6 (Blue Pill)** development board

---

## 🔌 Wiring Diagram & Pinout

Connect the adapter to the robot vacuum's motherboard service port according to the schematics and pinout below.

> **⚠️ Warning:** Make sure the logic voltage levels match (typically **3.3V** for STM32 and robot vacuum UART ports) to avoid damaging the motherboard.

### 1. Service Port & Board Pinout
<img src="DREAME_XIAOMI_UART_Reader/images/Robot_PINOUT.jpg" width="600" alt="Wiring Diagram">

### 2. STM32 Blue Pill Connection Schematic
<img src="DREAME_XIAOMI_UART_Reader/images/blue-pill_PINOUT.jpg" width="600" alt="Wiring Diagram">

| Adapter / STM32 Pin | Robot Vacuum Service Port | Description |
| :--- | :--- | :--- |
| **GND** | **GND** | Common Ground |
| **PA2** | **TX** | Transmit data to the vacuum |
| **PA3** | **RX** | Receive data from the vacuum |

---

## 💾 Firmware & Flashing

1. Download the firmware sketch.
2. Flash the firmware onto your **STM32 Blue Pill** board or Arduino IDE.
3. Connect the adapter to your PC via USB.

---

## 🚀 How to Read Logs

1. Open any serial terminal on your PC (**Arduino Serial Monitor**).
2. Select the **COM port** assigned to your adapter.
3. Set the connection parameters:
   * **Baud rate:** `115200` *(standard for most models; try `921600` if you see garbled text)*
   * **Data bits:** `8`
   * **Stop bits:** `1`
   * **Parity:** `None`
4. Connect the adapter to the robot vacuum; the robot vacuum must be switched off ! Press the power button..

---

## 📺 Video Tutorial

Watch the full step-by-step guide on how to build the diagnostic test bench, assemble this adapter, and read error logs on YouTube:

https://youtu.be/NM5eMFoTs1U
