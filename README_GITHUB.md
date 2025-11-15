# LM8-IRRD Modbus RTU Library

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C](https://img.shields.io/badge/Language-C99-blue.svg)](https://en.wikipedia.org/wiki/C99)
[![Platform: Linux](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)](https://www.kernel.org/)

A comprehensive C library for communicating with LM8-IRRD Weighing Controller via Modbus RTU protocol over RS232/RS485.

> **Note:** This library was generated using AI based on the official LM8-IRRD manufacturer's manual and technical documentation.

## 📋 Table of Contents

- [Features](#features)
- [Quick Start](#quick-start)
- [Installation](#installation)
- [Usage Examples](#usage-examples)
- [Hardware Connection](#hardware-connection)
- [Documentation](#documentation)
- [API Reference](#api-reference)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)
- [License](#license)

## ✨ Features

- ✅ Full Modbus RTU protocol implementation
- ✅ Read current weight with high precision
- ✅ Control up to 3 alarm outputs
- ✅ Tare weight management
- ✅ Configurable weight units (g, Kg, Ton)
- ✅ RS232/RS485 support
- ✅ CRC16 validation
- ✅ Float ↔ Modbus format conversion
- ✅ Comprehensive error handling
- ✅ Well-documented code
- ✅ Example applications included

## 🚀 Quick Start

```bash
# Clone the repository
git clone https://github.com/yourusername/lm8-modbus.git
cd lm8-modbus

# Compile
make

# Run simple example (no hardware required)
./example_usage

# Run real controller (requires LM8 device connected)
sudo ./lm8_controller
```

## 📦 Installation

### Prerequisites

- GCC compiler
- Linux operating system (tested on Ubuntu 24)
- Serial port (USB-to-RS232/RS485 adapter)
- LM8-IRRD Weighing Controller

### Build from Source

```bash
# Clone repository
git clone https://github.com/yourusername/lm8-modbus.git
cd lm8-modbus

# Build library and examples
make

# Optional: Install system-wide
sudo make install
```

## 💡 Usage Examples

### Reading Weight

```c
#include "lm8_modbus.h"
#include "lm8_serial.h"

int main() {
    // Configure serial port
    lm8_serial_config_t config = {
        .port = "/dev/ttyUSB0",
        .baudrate = 9600,
        .data_bits = 8,
        .stop_bits = 1,
        .parity = 'N',
        .timeout_ms = 1000
    };
    
    int fd = lm8_serial_init(&config);
    
    // Read weight
    uint8_t tx_buffer[256], rx_buffer[256];
    uint16_t tx_len = lm8_read_weight(0x01, tx_buffer);
    
    lm8_serial_send(fd, tx_buffer, tx_len);
    int rx_len = lm8_serial_receive(fd, rx_buffer, sizeof(rx_buffer));
    
    lm8_modbus_response_t response;
    if (lm8_parse_response(rx_buffer, rx_len, &response)) {
        float weight = lm8_extract_weight(&response);
        printf("Weight: %.2f kg\n", weight);
    }
    
    lm8_serial_close(fd);
    return 0;
}
```

### Setting Alarm

```c
// Set Alarm 1 to 100 kg
uint8_t buffer[256];
uint16_t len = lm8_write_alarm(0x01, 1, 100.0f, buffer);
lm8_serial_send(fd, buffer, len);

// Set alarm mode to HIGH
len = lm8_set_alarm_mode(0x01, 1, LM8_ALARM_HIGH, buffer);
lm8_serial_send(fd, buffer, len);
```

### Clearing Tare

```c
uint8_t buffer[256];
uint16_t len = lm8_clear_tare(0x01, buffer);
lm8_serial_send(fd, buffer, len);
```

## 🔌 Hardware Connection

### RS232 Connection

```
LM8-IRRD          USB-to-RS232
-----------       -------------
TXD (Pin 2)  -->  RXD
RXD (Pin 3)  <--  TXD
GND (Pin 5)  ---  GND
```

### RS485 Connection

```
LM8-IRRD          USB-to-RS485
-----------       -------------
A+ (Pin 7)   -->  A+
B- (Pin 8)   <--  B-
GND          ---  GND
```

## 📚 Documentation

- [Quick Start Guide (Thai)](QUICKSTART_TH.md) - คู่มือเริ่มต้นภาษาไทย
- [Register Map](REGISTER_MAP.md) - Complete Modbus register reference
- [Project Overview](PROJECT_OVERVIEW.md) - สรุปภาพรวมโปรเจค
- [Changelog](CHANGELOG.md) - Version history

## 🔧 API Reference

### Core Functions

| Function | Description |
|----------|-------------|
| `lm8_read_weight()` | Read current weight value |
| `lm8_write_alarm()` | Set alarm threshold |
| `lm8_set_alarm_mode()` | Configure alarm mode (High/Low) |
| `lm8_clear_tare()` | Clear tare weight |
| `lm8_set_unit()` | Set weight unit (g/Kg/T) |

### Serial Port Functions

| Function | Description |
|----------|-------------|
| `lm8_serial_init()` | Initialize serial port |
| `lm8_serial_send()` | Send data |
| `lm8_serial_receive()` | Receive data |
| `lm8_serial_close()` | Close serial port |

### Low-Level Functions

| Function | Description |
|----------|-------------|
| `lm8_build_read_request()` | Build Modbus read request |
| `lm8_build_write_single_request()` | Build write single register request |
| `lm8_build_write_multi_request()` | Build write multiple registers request |
| `lm8_parse_response()` | Parse Modbus response |
| `lm8_crc16()` | Calculate CRC16 checksum |

## 🐛 Troubleshooting

### Cannot open serial port

```bash
# Check if port exists
ls -l /dev/ttyUSB0

# Add user to dialout group
sudo usermod -a -G dialout $USER
# Then log out and log back in

# Or run with sudo
sudo ./lm8_controller
```

### No response from device

1. Check wiring connections
2. Verify baud rate (9600 or 19200)
3. Confirm device address (default: 0x01)
4. Increase timeout value

### CRC errors

1. Check cable quality
2. Reduce baud rate
3. Add delay between send and receive
4. Check for electromagnetic interference

## 🗺️ Roadmap

- [ ] Windows serial port support
- [ ] Modbus TCP/IP support
- [ ] Python bindings
- [ ] Async/non-blocking I/O
- [ ] Web interface
- [ ] MQTT integration

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the project
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Based on LM8-IRRD Instruction Manual
- Modbus RTU protocol specification from Modbus.org
- MYPIN Technology Co., Ltd. for the LM8 series hardware

## 📞 Contact

- **MYPIN Website**: [www.mypinchina.com](http://www.mypinchina.com)
- **Email**: sale@mypinchina.com
- **WeChat**: 86-18689341985

## ⚙️ Technical Specifications

- **Language**: C99
- **Platform**: Linux (Ubuntu 24 tested)
- **Communication**: Modbus RTU
- **Baud Rate**: 9600 / 19200 bps
- **Data Format**: 8-N-1 (8 data bits, No parity, 1 stop bit)
- **Protocol**: Modbus RTU over RS232/RS485

---

Made with ❤️ for industrial automation
