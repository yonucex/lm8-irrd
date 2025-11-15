/**
 * LM8-IRRD Modbus Library Usage Example
 * 
 * This example demonstrates how to use the LM8 Modbus library
 * to communicate with LM8-IRRD weighing controller
 */

#include <stdio.h>
#include <string.h>
#include "lm8_modbus.h"

// Simulated serial port functions (replace with actual implementation)
// You need to implement these functions for your specific platform
// (e.g., using UART, RS485, or serial port library)

void serial_send(const uint8_t *data, uint16_t length)
{
    printf("TX: ");
    for (uint16_t i = 0; i < length; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

uint16_t serial_receive(uint8_t *buffer, uint16_t max_length)
{
    // Example response for reading weight (28054.2888)
    // This would be replaced with actual serial port read
    uint8_t example_response[] = {0x01, 0x03, 0x04, 0x6D, 0x96, 0x49, 0xF3, 0x71, 0x66};
    uint16_t len = sizeof(example_response);
    
    if (len > max_length) len = max_length;
    memcpy(buffer, example_response, len);
    
    printf("RX: ");
    for (uint16_t i = 0; i < len; i++) {
        printf("%02X ", buffer[i]);
    }
    printf("\n");
    
    return len;
}

// Example 1: Read current weight
void example_read_weight(void)
{
    printf("\n=== Example 1: Read Weight ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    uint8_t device_addr = 0x01; // Device ID = 1
    
    // Build request to read weight
    uint16_t tx_len = lm8_read_weight(device_addr, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    // Receive response
    uint16_t rx_len = serial_receive(rx_buffer, sizeof(rx_buffer));
    
    // Parse response
    lm8_modbus_response_t response;
    if (lm8_parse_response(rx_buffer, rx_len, &response)) {
        float weight = lm8_extract_weight(&response);
        printf("Weight: %.4f\n", weight);
    } else {
        printf("Error reading weight\n");
    }
}

// Example 2: Set alarm value
void example_set_alarm(void)
{
    printf("\n=== Example 2: Set Alarm 1 to 100.5 kg ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t device_addr = 0x01;
    float alarm_value = 100.5f;
    
    // Build request to write alarm 1 value
    uint16_t tx_len = lm8_write_alarm(device_addr, 1, alarm_value, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    printf("Alarm 1 set to: %.2f\n", alarm_value);
}

// Example 3: Set alarm mode to High
void example_set_alarm_mode(void)
{
    printf("\n=== Example 3: Set Alarm 1 Mode to HIGH ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t device_addr = 0x01;
    
    // Build request to set alarm 1 mode to HIGH
    uint16_t tx_len = lm8_set_alarm_mode(device_addr, 1, LM8_ALARM_HIGH, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    printf("Alarm 1 mode set to HIGH\n");
}

// Example 4: Clear tare weight
void example_clear_tare(void)
{
    printf("\n=== Example 4: Clear Tare ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t device_addr = 0x01;
    
    // Build request to clear tare
    uint16_t tx_len = lm8_clear_tare(device_addr, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    printf("Tare cleared\n");
}

// Example 5: Set weight unit to Kg
void example_set_unit(void)
{
    printf("\n=== Example 5: Set Unit to Kg ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t device_addr = 0x01;
    
    // Build request to set unit to Kg
    uint16_t tx_len = lm8_set_unit(device_addr, LM8_UNIT_KG, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    printf("Unit set to Kg\n");
}

// Example 6: Read multiple parameters
void example_read_parameters(void)
{
    printf("\n=== Example 6: Read Alarm 1 Value ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    uint8_t device_addr = 0x01;
    
    // Build request to read alarm 1
    uint16_t tx_len = lm8_read_alarm(device_addr, 1, tx_buffer);
    
    // Send request
    serial_send(tx_buffer, tx_len);
    
    printf("Reading Alarm 1 value...\n");
}

// Example 7: Manual Modbus request (advanced)
void example_manual_request(void)
{
    printf("\n=== Example 7: Manual Modbus Request ===\n");
    
    uint8_t tx_buffer[256];
    uint8_t device_addr = 0x01;
    
    // Read hysteresis value (1 word at address 0x000C)
    uint16_t tx_len = lm8_build_read_request(device_addr, LM8_REG_HY1, 1, tx_buffer);
    
    serial_send(tx_buffer, tx_len);
    
    printf("Reading Hysteresis value...\n");
}

// Example 8: Float to Modbus conversion
void example_float_conversion(void)
{
    printf("\n=== Example 8: Float Conversion ===\n");
    
    float test_values[] = {100.5, -50.25, 0.0, 1234.5678};
    
    for (int i = 0; i < 4; i++) {
        uint16_t high, low;
        lm8_float_to_modbus(test_values[i], &high, &low);
        
        printf("Float: %10.4f -> High: 0x%04X, Low: 0x%04X", 
               test_values[i], high, low);
        
        float converted = lm8_modbus_to_float(high, low);
        printf(" -> Back: %10.4f\n", converted);
    }
}

int main(void)
{
    printf("LM8-IRRD Modbus Library Examples\n");
    printf("=================================\n");
    
    // Run examples
    example_read_weight();
    example_set_alarm();
    example_set_alarm_mode();
    example_clear_tare();
    example_set_unit();
    example_read_parameters();
    example_manual_request();
    example_float_conversion();
    
    printf("\n=== Examples Complete ===\n");
    
    return 0;
}
