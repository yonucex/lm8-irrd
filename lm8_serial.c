/**
 * Serial Port Implementation for LM8-IRRD Modbus
 * Linux implementation using termios
 */

#include "lm8_serial.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>

#ifdef __linux__
#include <linux/serial.h>
#endif

// Convert baudrate to termios constant
static speed_t get_baudrate(int baudrate)
{
    switch (baudrate) {
        case 9600:   return B9600;
        case 19200:  return B19200;
        case 38400:  return B38400;
        case 57600:  return B57600;
        case 115200: return B115200;
        default:     return B9600;
    }
}

int lm8_serial_init(const lm8_serial_config_t *config)
{
    // Open serial port
    int fd = open(config->port, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0) {
        perror("Failed to open serial port");
        return -1;
    }
    
    // Configure serial port
    struct termios tty;
    memset(&tty, 0, sizeof(tty));
    
    if (tcgetattr(fd, &tty) != 0) {
        perror("Failed to get serial attributes");
        close(fd);
        return -1;
    }
    
    // Set baud rate
    speed_t speed = get_baudrate(config->baudrate);
    cfsetospeed(&tty, speed);
    cfsetispeed(&tty, speed);
    
    // Set data bits
    tty.c_cflag &= ~CSIZE;
    switch (config->data_bits) {
        case 5: tty.c_cflag |= CS5; break;
        case 6: tty.c_cflag |= CS6; break;
        case 7: tty.c_cflag |= CS7; break;
        case 8: 
        default: tty.c_cflag |= CS8; break;
    }
    
    // Set parity
    switch (config->parity) {
        case 'E':
        case 'e':
            tty.c_cflag |= PARENB;
            tty.c_cflag &= ~PARODD;
            break;
        case 'O':
        case 'o':
            tty.c_cflag |= PARENB;
            tty.c_cflag |= PARODD;
            break;
        case 'N':
        case 'n':
        default:
            tty.c_cflag &= ~PARENB;
            break;
    }
    
    // Set stop bits
    if (config->stop_bits == 2) {
        tty.c_cflag |= CSTOPB;
    } else {
        tty.c_cflag &= ~CSTOPB;
    }
    
    // Control modes
    tty.c_cflag |= (CLOCAL | CREAD);    // Enable receiver, ignore modem control lines
#ifdef CRTSCTS
    tty.c_cflag &= ~CRTSCTS;             // Disable hardware flow control
#endif
    
    // Input modes
    tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Disable software flow control
    tty.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL);
    
    // Output modes
    tty.c_oflag &= ~OPOST;  // Raw output
    
    // Local modes
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Raw input
    
    // Set timeout (in deciseconds)
    tty.c_cc[VMIN] = 0;
    tty.c_cc[VTIME] = config->timeout_ms / 100;  // Convert ms to deciseconds
    
    // Apply settings
    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        perror("Failed to set serial attributes");
        close(fd);
        return -1;
    }
    
    // Flush buffers
    tcflush(fd, TCIOFLUSH);
    
    return fd;
}

void lm8_serial_close(int fd)
{
    if (fd >= 0) {
        close(fd);
    }
}

int lm8_serial_send(int fd, const uint8_t *data, uint16_t length)
{
    if (fd < 0) {
        return -1;
    }
    
    int bytes_written = write(fd, data, length);
    if (bytes_written < 0) {
        perror("Failed to write to serial port");
        return -1;
    }
    
    // Wait for transmission to complete
    tcdrain(fd);
    
    return bytes_written;
}

int lm8_serial_receive(int fd, uint8_t *buffer, uint16_t max_length)
{
    if (fd < 0) {
        return -1;
    }
    
    int bytes_read = read(fd, buffer, max_length);
    if (bytes_read < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            // Timeout
            return 0;
        }
        perror("Failed to read from serial port");
        return -1;
    }
    
    return bytes_read;
}

void lm8_serial_flush(int fd)
{
    if (fd >= 0) {
        tcflush(fd, TCIOFLUSH);
    }
}

int lm8_serial_set_rs485(int fd, bool enable)
{
#ifdef __linux__
    struct serial_rs485 rs485conf;
    
    // Get current RS485 configuration
    if (ioctl(fd, TIOCGRS485, &rs485conf) < 0) {
        // RS485 not supported
        return -1;
    }
    
    if (enable) {
        // Enable RS485 mode
        rs485conf.flags |= SER_RS485_ENABLED;
        rs485conf.flags |= SER_RS485_RTS_ON_SEND;
        rs485conf.flags &= ~(SER_RS485_RTS_AFTER_SEND);
        rs485conf.delay_rts_before_send = 0;
        rs485conf.delay_rts_after_send = 0;
    } else {
        // Disable RS485 mode
        rs485conf.flags &= ~SER_RS485_ENABLED;
    }
    
    // Set RS485 configuration
    if (ioctl(fd, TIOCSRS485, &rs485conf) < 0) {
        perror("Failed to set RS485 mode");
        return -1;
    }
    
    return 0;
#else
    (void)fd;
    (void)enable;
    // RS485 not supported on this platform
    return -1;
#endif
}
