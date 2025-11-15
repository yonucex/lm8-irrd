/**
 * Serial Port Implementation for LM8-IRRD Modbus
 * 
 * Linux implementation using termios
 * Supports RS232 and RS485
 */

#ifndef LM8_SERIAL_H
#define LM8_SERIAL_H

#include <stdint.h>
#include <stdbool.h>

// Serial port configuration
typedef struct {
    const char *port;      // Serial port path (e.g., "/dev/ttyUSB0")
    int baudrate;          // Baud rate (9600 or 19200)
    int data_bits;         // Data bits (usually 8)
    int stop_bits;         // Stop bits (usually 1)
    char parity;           // Parity: 'N' (None), 'E' (Even), 'O' (Odd)
    int timeout_ms;        // Read timeout in milliseconds
} lm8_serial_config_t;

/**
 * Initialize serial port
 * @param config Serial port configuration
 * @return File descriptor on success, -1 on error
 */
int lm8_serial_init(const lm8_serial_config_t *config);

/**
 * Close serial port
 * @param fd File descriptor
 */
void lm8_serial_close(int fd);

/**
 * Send data via serial port
 * @param fd File descriptor
 * @param data Data buffer to send
 * @param length Length of data
 * @return Number of bytes sent, -1 on error
 */
int lm8_serial_send(int fd, const uint8_t *data, uint16_t length);

/**
 * Receive data from serial port
 * @param fd File descriptor
 * @param buffer Buffer to store received data
 * @param max_length Maximum buffer length
 * @return Number of bytes received, -1 on error, 0 on timeout
 */
int lm8_serial_receive(int fd, uint8_t *buffer, uint16_t max_length);

/**
 * Flush serial port buffers
 * @param fd File descriptor
 */
void lm8_serial_flush(int fd);

/**
 * Set RS485 mode (if supported by hardware)
 * @param fd File descriptor
 * @param enable true to enable RS485 mode
 * @return 0 on success, -1 on error
 */
int lm8_serial_set_rs485(int fd, bool enable);

#endif // LM8_SERIAL_H
