# Satellite Power Management System (PMS) - Communication Protocol

## 🚀 Overview
This repository contains a robust, lightweight communication protocol (SSP - Simple Satellite Protocol) developed for a Power Management Board in a CubeSat/SmallSat project. The protocol ensures reliable data exchange between the On-Board Computer (OBC), Ground Station (GS), and the Power Unit.

## 🛠️ Key Technical Features
- **Microcontroller:** STM32 (ARM Cortex-M4) using HAL Drivers.
- **Protocol Design:** Frame-based communication with start/stop flags (`0xC0`).
- **Error Detection:** Implements **CRC-16/MCRF4XX** with bit reflection for high data integrity in harsh environments.
- **Command Set:** Supports PING, ACK/NACK, Telemetry Retrieval, and Power Switching (ON/OFF).
- **Architecture:** - Asynchronous Interrupt-driven UART handling.
    - DMA-based ADC multi-channel scanning (16 channels) for real-time telemetry.
    - Modular design separating CRC logic from protocol state machines.

## 📡 Protocol Frame Structure
| Flag | Dest | Src | Cmd | Data Len | Payload | CRC16 (L) | CRC16 (H) | Flag |
|------|------|-----|-----|----------|---------|-----------|-----------|------|
| 0xC0 | 1B   | 1B  | 1B  | 1B       | Var     | 1B        | 1B        | 0xC0 |

## 💻 Code Snippet: CRC-16 Calculation
```c
// High-reliability CRC calculation used for Space-Grade communication
uint16_t crc16_mcrf4xx(const uint8_t *data, uint16_t length) {
    uint16_t crc = 0xFFFF;
    // ... bit reflection and polynomial (0x1021) calculation
    return crc;
}
