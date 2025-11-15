/**
 * LM8-IRRD Real-World Example with Serial Port
 * 
 * This example shows how to use the library with actual serial port
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "lm8_modbus.h"
#include "lm8_serial.h"

// Configuration
#define SERIAL_PORT     "/dev/ttyUSB0"  // Change to your serial port
#define DEVICE_ADDR     0x01            // LM8 device address
#define BAUDRATE        9600            // 9600 or 19200
#define TIMEOUT_MS      1000            // 1 second timeout

// Global serial port file descriptor
static int serial_fd = -1;

// Initialize serial port
bool init_serial(void)
{
    lm8_serial_config_t config = {
        .port = SERIAL_PORT,
        .baudrate = BAUDRATE,
        .data_bits = 8,
        .stop_bits = 1,
        .parity = 'N',
        .timeout_ms = TIMEOUT_MS
    };
    
    serial_fd = lm8_serial_init(&config);
    if (serial_fd < 0) {
        fprintf(stderr, "Failed to open serial port: %s\n", SERIAL_PORT);
        return false;
    }
    
    printf("Serial port opened: %s\n", SERIAL_PORT);
    printf("Baudrate: %d, Data: 8, Stop: 1, Parity: None\n", BAUDRATE);
    
    // Optional: Enable RS485 mode if using RS485
    // lm8_serial_set_rs485(serial_fd, true);
    
    return true;
}

// Read weight from LM8
bool read_weight(float *weight)
{
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    
    // Build request
    uint16_t tx_len = lm8_read_weight(DEVICE_ADDR, tx_buffer);
    
    // Send request
    printf("TX: ");
    for (int i = 0; i < tx_len; i++) {
        printf("%02X ", tx_buffer[i]);
    }
    printf("\n");
    
    if (lm8_serial_send(serial_fd, tx_buffer, tx_len) < 0) {
        fprintf(stderr, "Failed to send data\n");
        return false;
    }
    
    // Wait a bit for response
    usleep(50000);  // 50ms
    
    // Receive response
    int rx_len = lm8_serial_receive(serial_fd, rx_buffer, sizeof(rx_buffer));
    if (rx_len <= 0) {
        fprintf(stderr, "No response received\n");
        return false;
    }
    
    printf("RX: ");
    for (int i = 0; i < rx_len; i++) {
        printf("%02X ", rx_buffer[i]);
    }
    printf("\n");
    
    // Parse response
    lm8_modbus_response_t response;
    if (!lm8_parse_response(rx_buffer, rx_len, &response)) {
        fprintf(stderr, "Failed to parse response\n");
        return false;
    }
    
    // Extract weight
    *weight = lm8_extract_weight(&response);
    return true;
}

// Set alarm value
bool set_alarm(uint8_t alarm_num, float value)
{
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    
    // Build request
    uint16_t tx_len = lm8_write_alarm(DEVICE_ADDR, alarm_num, value, tx_buffer);
    
    printf("Setting Alarm %d to %.2f\n", alarm_num, value);
    printf("TX: ");
    for (int i = 0; i < tx_len; i++) {
        printf("%02X ", tx_buffer[i]);
    }
    printf("\n");
    
    if (lm8_serial_send(serial_fd, tx_buffer, tx_len) < 0) {
        fprintf(stderr, "Failed to send data\n");
        return false;
    }
    
    // Wait for response
    usleep(50000);  // 50ms
    
    int rx_len = lm8_serial_receive(serial_fd, rx_buffer, sizeof(rx_buffer));
    if (rx_len <= 0) {
        fprintf(stderr, "No response received\n");
        return false;
    }
    
    printf("RX: ");
    for (int i = 0; i < rx_len; i++) {
        printf("%02X ", rx_buffer[i]);
    }
    printf("\n");
    
    return true;
}

// Clear tare
bool clear_tare(void)
{
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    
    uint16_t tx_len = lm8_clear_tare(DEVICE_ADDR, tx_buffer);
    
    printf("Clearing tare...\n");
    printf("TX: ");
    for (int i = 0; i < tx_len; i++) {
        printf("%02X ", tx_buffer[i]);
    }
    printf("\n");
    
    if (lm8_serial_send(serial_fd, tx_buffer, tx_len) < 0) {
        fprintf(stderr, "Failed to send data\n");
        return false;
    }
    
    usleep(50000);  // 50ms
    
    int rx_len = lm8_serial_receive(serial_fd, rx_buffer, sizeof(rx_buffer));
    if (rx_len <= 0) {
        fprintf(stderr, "No response received\n");
        return false;
    }
    
    printf("RX: ");
    for (int i = 0; i < rx_len; i++) {
        printf("%02X ", rx_buffer[i]);
    }
    printf("\n");
    
    return true;
}

// Continuous monitoring
void continuous_monitoring(int duration_seconds)
{
    printf("\n=== Continuous Monitoring (%d seconds) ===\n", duration_seconds);
    
    time_t start_time = time(NULL);
    while (time(NULL) - start_time < duration_seconds) {
        float weight;
        if (read_weight(&weight)) {
            printf("Weight: %.4f kg\n", weight);
        }
        sleep(1);  // Read every second
    }
}

void print_menu(void)
{
    printf("\n=== LM8-IRRD Control Menu ===\n");
    printf("1. Read weight\n");
    printf("2. Set Alarm 1\n");
    printf("3. Set Alarm 2\n");
    printf("4. Clear tare\n");
    printf("5. Set unit to Kg\n");
    printf("6. Continuous monitoring (10 seconds)\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

int main(int argc, char *argv[])
{
    printf("LM8-IRRD Modbus Controller\n");
    printf("==========================\n");
    
    // Initialize serial port
    if (!init_serial()) {
        return 1;
    }
    
    // Check if command line arguments provided
    if (argc > 1) {
        if (strcmp(argv[1], "read") == 0) {
            float weight;
            if (read_weight(&weight)) {
                printf("Weight: %.4f kg\n", weight);
            }
        } else if (strcmp(argv[1], "monitor") == 0) {
            continuous_monitoring(10);
        }
        
        lm8_serial_close(serial_fd);
        return 0;
    }
    
    // Interactive menu
    int choice;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            choice = -1;
            while (getchar() != '\n');  // Clear input buffer
        }
        
        switch (choice) {
            case 1: {
                float weight;
                if (read_weight(&weight)) {
                    printf("\n*** Weight: %.4f kg ***\n", weight);
                }
                break;
            }
            
            case 2: {
                float alarm_value;
                printf("Enter Alarm 1 value: ");
                if (scanf("%f", &alarm_value) == 1) {
                    set_alarm(1, alarm_value);
                }
                break;
            }
            
            case 3: {
                float alarm_value;
                printf("Enter Alarm 2 value: ");
                if (scanf("%f", &alarm_value) == 1) {
                    set_alarm(2, alarm_value);
                }
                break;
            }
            
            case 4:
                clear_tare();
                break;
            
            case 5: {
                uint8_t tx_buffer[256];
                uint16_t tx_len = lm8_set_unit(DEVICE_ADDR, LM8_UNIT_KG, tx_buffer);
                lm8_serial_send(serial_fd, tx_buffer, tx_len);
                printf("Unit set to Kg\n");
                break;
            }
            
            case 6:
                continuous_monitoring(10);
                break;
            
            case 0:
                printf("Exiting...\n");
                break;
            
            default:
                printf("Invalid choice\n");
                break;
        }
    } while (choice != 0);
    
    // Close serial port
    lm8_serial_close(serial_fd);
    
    return 0;
}
