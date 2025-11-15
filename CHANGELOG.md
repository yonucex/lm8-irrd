# Changelog

All notable changes to LM8-IRRD Modbus Library will be documented in this file.

## [1.0.0] - 2024-11-15

### Added
- Initial release of LM8-IRRD Modbus RTU Library
- Core Modbus protocol implementation
  - CRC16 calculation with lookup table
  - Read Holding Registers (0x03)
  - Write Single Register (0x06)
  - Write Multiple Registers (0x10)
  
- Weight measurement functions
  - Read current weight (PV)
  - Float to Modbus format conversion
  - Modbus format to float conversion
  - Support for negative values
  
- Alarm control functions
  - Read/write alarm values (AL1, AL2, AL3)
  - Set alarm modes (High/Low)
  - Hysteresis configuration
  
- General control functions
  - Clear tare weight
  - Set weight unit (g, Kg, Ton)
  - Read/write custom parameters
  
- Serial port implementation for Linux
  - RS232 support
  - RS485 support (hardware dependent)
  - Configurable baud rate (9600, 19200)
  - Timeout handling
  - Hardware flow control (optional)
  
- Example programs
  - Simple usage examples (example_usage.c)
  - Real-world controller with serial port (lm8_controller.c)
  - Interactive menu interface
  - Continuous monitoring mode
  
- Documentation
  - Comprehensive README in English
  - Quick start guide in Thai (QUICKSTART_TH.md)
  - Complete register map reference (REGISTER_MAP.md)
  - Inline code documentation
  
- Build system
  - Makefile for easy compilation
  - Static library generation
  - Multiple executable targets

### Features
- Full Modbus RTU protocol support
- Direct load cell connection (1-4 load cells, 24-bit A/D)
- Digital input/output support
- 4-20mA / 0-10V transmit output
- RS232/RS485/RJ45 communication
- Peak value holding function
- Data filtering (0-20 levels)
- Parameter locking
- Cross-platform compatible (Linux tested)

### Technical Specifications
- Language: C99
- Platform: Linux (Ubuntu 24 tested)
- Dependencies: None (uses standard C library)
- Communication: Modbus RTU
- Baud Rate: 9600 / 19200 bps
- Data Format: 8-N-1 (8 data bits, No parity, 1 stop bit)

### Known Limitations
- Serial port implementation is Linux-specific (uses termios)
- RS485 mode requires hardware support
- No Windows support in current version
- Maximum message size: 256 bytes
- Tested only with LM8-IRRD model

## Future Enhancements (Planned)

### [1.1.0] - Planned
- [ ] Windows serial port support
- [ ] Async/non-blocking I/O
- [ ] Connection pooling for multiple devices
- [ ] Logging functionality
- [ ] Configuration file support
- [ ] Python bindings

### [1.2.0] - Planned
- [ ] TCP/IP Modbus support (Modbus TCP)
- [ ] Web interface
- [ ] Data logging to database
- [ ] MQTT integration
- [ ] REST API wrapper

### [2.0.0] - Planned
- [ ] Support for other LM series models
- [ ] Advanced calibration functions
- [ ] Multi-device synchronization
- [ ] Real-time graphing
- [ ] Mobile app integration

## Bug Fixes
- None reported yet

## Breaking Changes
- None (initial release)

## Contributors
- Initial development based on LM8-IRRD Instruction Manual
- Modbus RTU protocol implementation following Modbus.org specifications

## License
MIT License - See LICENSE file for details

## References
- LM8-IRRD Instruction Manual
- Modbus RTU Protocol Specification
- MYPIN Product Documentation: www.mypinchina.com
