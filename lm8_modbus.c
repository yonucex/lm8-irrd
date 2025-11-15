/**
 * LM8-IRRD Modbus RTU Library Implementation
 */

#include "lm8_modbus.h"
#include <string.h>

// CRC16 Modbus lookup table
static const uint16_t crc16_table[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
    0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
    0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
    0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
    0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
    0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
    0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
    0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
    0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
    0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
    0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
    0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
    0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
    0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
    0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};

uint16_t lm8_crc16(const uint8_t *buffer, uint16_t length)
{
    uint16_t crc = 0xFFFF;
    
    for (uint16_t i = 0; i < length; i++) {
        uint8_t index = crc ^ buffer[i];
        crc = (crc >> 8) ^ crc16_table[index];
    }
    
    return crc;
}

uint16_t lm8_build_read_request(uint8_t device_addr, uint16_t reg_addr, 
                                 uint16_t reg_count, uint8_t *buffer)
{
    buffer[0] = device_addr;
    buffer[1] = MODBUS_FC_READ_HOLDING_REGISTERS;
    buffer[2] = (reg_addr >> 8) & 0xFF;  // Address high byte
    buffer[3] = reg_addr & 0xFF;         // Address low byte
    buffer[4] = (reg_count >> 8) & 0xFF; // Count high byte
    buffer[5] = reg_count & 0xFF;        // Count low byte
    
    uint16_t crc = lm8_crc16(buffer, 6);
    buffer[6] = crc & 0xFF;        // CRC low byte
    buffer[7] = (crc >> 8) & 0xFF; // CRC high byte
    
    return 8;
}

uint16_t lm8_build_write_single_request(uint8_t device_addr, uint16_t reg_addr,
                                         uint16_t value, uint8_t *buffer)
{
    buffer[0] = device_addr;
    buffer[1] = MODBUS_FC_WRITE_SINGLE_REGISTER;
    buffer[2] = (reg_addr >> 8) & 0xFF;  // Address high byte
    buffer[3] = reg_addr & 0xFF;         // Address low byte
    buffer[4] = (value >> 8) & 0xFF;     // Value high byte
    buffer[5] = value & 0xFF;            // Value low byte
    
    uint16_t crc = lm8_crc16(buffer, 6);
    buffer[6] = crc & 0xFF;        // CRC low byte
    buffer[7] = (crc >> 8) & 0xFF; // CRC high byte
    
    return 8;
}

uint16_t lm8_build_write_multi_request(uint8_t device_addr, uint16_t reg_addr,
                                        uint16_t reg_count, const uint16_t *values,
                                        uint8_t *buffer)
{
    buffer[0] = device_addr;
    buffer[1] = MODBUS_FC_WRITE_MULTIPLE_REGISTERS;
    buffer[2] = (reg_addr >> 8) & 0xFF;  // Address high byte
    buffer[3] = reg_addr & 0xFF;         // Address low byte
    buffer[4] = (reg_count >> 8) & 0xFF; // Count high byte
    buffer[5] = reg_count & 0xFF;        // Count low byte
    buffer[6] = reg_count * 2;           // Byte count
    
    uint16_t pos = 7;
    for (uint16_t i = 0; i < reg_count; i++) {
        buffer[pos++] = (values[i] >> 8) & 0xFF; // Value high byte
        buffer[pos++] = values[i] & 0xFF;        // Value low byte
    }
    
    uint16_t crc = lm8_crc16(buffer, pos);
    buffer[pos++] = crc & 0xFF;        // CRC low byte
    buffer[pos++] = (crc >> 8) & 0xFF; // CRC high byte
    
    return pos;
}

bool lm8_parse_response(const uint8_t *buffer, uint16_t length,
                        lm8_modbus_response_t *response)
{
    if (length < 5) {
        response->success = false;
        return false;
    }
    
    // Verify CRC
    uint16_t received_crc = buffer[length - 2] | (buffer[length - 1] << 8);
    uint16_t calculated_crc = lm8_crc16(buffer, length - 2);
    
    if (received_crc != calculated_crc) {
        response->success = false;
        return false;
    }
    
    response->device_addr = buffer[0];
    response->function_code = buffer[1];
    
    // Check for error response
    if (response->function_code & 0x80) {
        response->success = false;
        response->error_code = buffer[2];
        return false;
    }
    
    // Parse data
    if (response->function_code == MODBUS_FC_READ_HOLDING_REGISTERS) {
        uint8_t byte_count = buffer[2];
        response->data_len = byte_count;
        memcpy(response->data, &buffer[3], byte_count);
    } else {
        response->data_len = length - 4; // Excluding addr, fc, and crc
        memcpy(response->data, &buffer[2], response->data_len);
    }
    
    response->success = true;
    return true;
}

void lm8_float_to_modbus(float weight, uint16_t *high_word, uint16_t *low_word)
{
    // Handle negative values
    bool is_negative = (weight < 0);
    if (is_negative) {
        weight = -weight;
    }
    
    // Split into integer and decimal parts
    int32_t int_part = (int32_t)weight;
    float decimal_part = weight - int_part;
    
    // Convert decimal to 16-bit fixed point (0-65535 represents 0.0-0.99998)
    uint16_t decimal_fixed = (uint16_t)(decimal_part * 65536.0f);
    
    *high_word = (uint16_t)int_part;
    *low_word = decimal_fixed;
    
    // Apply negative sign to high word if needed
    if (is_negative) {
        *high_word = (~*high_word) + 1;  // Two's complement
        if (*low_word != 0) {
            *high_word -= 1;
            *low_word = (~*low_word) + 1;
        }
    }
}

float lm8_modbus_to_float(uint16_t high_word, uint16_t low_word)
{
    // Check if negative (MSB of high word is 1)
    bool is_negative = (high_word & 0x8000) != 0;
    
    if (is_negative) {
        // Convert from two's complement
        if (low_word != 0) {
            low_word = (~low_word) + 1;
            high_word = (~(high_word + 1)) + 1;
        } else {
            high_word = (~high_word) + 1;
        }
    }
    
    // Combine integer and decimal parts
    float result = (float)high_word + ((float)low_word / 65536.0f);
    
    return is_negative ? -result : result;
}

uint16_t lm8_read_weight(uint8_t device_addr, uint8_t *buffer)
{
    return lm8_build_read_request(device_addr, LM8_REG_PV, 2, buffer);
}

uint16_t lm8_read_alarm(uint8_t device_addr, uint8_t alarm_num, uint8_t *buffer)
{
    uint16_t reg_addr;
    
    switch (alarm_num) {
        case 1: reg_addr = LM8_REG_AL1; break;
        case 2: reg_addr = LM8_REG_AL2; break;
        case 3: reg_addr = LM8_REG_AL3; break;
        default: return 0;
    }
    
    return lm8_build_read_request(device_addr, reg_addr, 2, buffer);
}

uint16_t lm8_write_alarm(uint8_t device_addr, uint8_t alarm_num, 
                         float value, uint8_t *buffer)
{
    uint16_t reg_addr;
    uint16_t high_word, low_word;
    
    switch (alarm_num) {
        case 1: reg_addr = LM8_REG_AL1; break;
        case 2: reg_addr = LM8_REG_AL2; break;
        case 3: reg_addr = LM8_REG_AL3; break;
        default: return 0;
    }
    
    lm8_float_to_modbus(value, &high_word, &low_word);
    
    uint16_t values[2] = {high_word, low_word};
    return lm8_build_write_multi_request(device_addr, reg_addr, 2, values, buffer);
}

uint16_t lm8_set_alarm_mode(uint8_t device_addr, uint8_t alarm_num,
                            lm8_alarm_mode_t mode, uint8_t *buffer)
{
    uint16_t reg_addr;
    
    switch (alarm_num) {
        case 1: reg_addr = LM8_REG_AM1; break;
        case 2: reg_addr = LM8_REG_AM2; break;
        case 3: reg_addr = LM8_REG_AM3; break;
        default: return 0;
    }
    
    return lm8_build_write_single_request(device_addr, reg_addr, (uint16_t)mode, buffer);
}

uint16_t lm8_clear_tare(uint8_t device_addr, uint8_t *buffer)
{
    // Write 0 to PVF register to clear tare
    uint16_t values[2] = {0, 0};
    return lm8_build_write_multi_request(device_addr, LM8_REG_PVF, 2, values, buffer);
}

uint16_t lm8_set_unit(uint8_t device_addr, lm8_unit_t unit, uint8_t *buffer)
{
    return lm8_build_write_single_request(device_addr, LM8_REG_UNT, (uint16_t)unit, buffer);
}

float lm8_extract_weight(const lm8_modbus_response_t *response)
{
    if (!response->success || response->data_len < 4) {
        return 0.0f;
    }
    
    // Extract high and low words from response data
    uint16_t high_word = (response->data[0] << 8) | response->data[1];
    uint16_t low_word = (response->data[2] << 8) | response->data[3];
    
    return lm8_modbus_to_float(high_word, low_word);
}
