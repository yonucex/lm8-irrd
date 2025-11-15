/**
 * LM8-IRRD Modbus RTU Library
 * 
 * Modbus library for LM8 series weighing controller
 * Supports reading weight values and controlling parameters
 */

#ifndef LM8_MODBUS_H
#define LM8_MODBUS_H

#include <stdint.h>
#include <stdbool.h>

// Modbus Function Codes
#define MODBUS_FC_READ_HOLDING_REGISTERS    0x03
#define MODBUS_FC_WRITE_SINGLE_REGISTER     0x06
#define MODBUS_FC_WRITE_MULTIPLE_REGISTERS  0x10

// LM8-IRRD Register Addresses
#define LM8_REG_PV          0x0062  // Weight value (2 words, read only)
#define LM8_REG_AL1         0x0000  // Alarm 1 value (2 words)
#define LM8_REG_AM1         0x0003  // Alarm 1 control (1 word)
#define LM8_REG_AL2         0x0004  // Alarm 2 value (2 words)
#define LM8_REG_AM2         0x0007  // Alarm 2 control (1 word)
#define LM8_REG_AL3         0x0008  // Alarm 3 value (2 words)
#define LM8_REG_AM3         0x000B  // Alarm 3 control (1 word)
#define LM8_REG_HY1         0x000C  // Hysteresis (1 word)
#define LM8_REG_ADD         0x000F  // ID Address (1 word)
#define LM8_REG_USP         0x0014  // Calibration weight (2 words)
#define LM8_REG_DP          0x0017  // Decimal point (1 word)
#define LM8_REG_SFT         0x0018  // Digital filter (1 word)
#define LM8_REG_TRL         0x001C  // Transmit low value (2 words)
#define LM8_REG_TRH         0x0020  // Transmit high value (2 words)
#define LM8_REG_UNT         0x0023  // Weight unit (1 word)
#define LM8_REG_LCK         0x0024  // Parameter lock (1 word)
#define LM8_REG_PVF         0x0010  // Tare weight (2 words)

// Alarm Control Modes
typedef enum {
    LM8_ALARM_LOW = 0,   // Low output
    LM8_ALARM_HIGH = 1   // High output
} lm8_alarm_mode_t;

// Weight Units
typedef enum {
    LM8_UNIT_GRAM = 0,
    LM8_UNIT_KG = 1,
    LM8_UNIT_TON = 2
} lm8_unit_t;

// Modbus Response Structure
typedef struct {
    uint8_t device_addr;
    uint8_t function_code;
    uint8_t data[256];
    uint16_t data_len;
    bool success;
    uint8_t error_code;
} lm8_modbus_response_t;

// Function Prototypes

/**
 * Calculate Modbus RTU CRC16
 * @param buffer Data buffer
 * @param length Buffer length
 * @return CRC16 value
 */
uint16_t lm8_crc16(const uint8_t *buffer, uint16_t length);

/**
 * Build Modbus RTU request frame
 * @param device_addr Device address (1-250)
 * @param function_code Function code
 * @param reg_addr Register address
 * @param reg_count Number of registers
 * @param buffer Output buffer
 * @return Frame length
 */
uint16_t lm8_build_read_request(uint8_t device_addr, uint16_t reg_addr, 
                                 uint16_t reg_count, uint8_t *buffer);

/**
 * Build write single register request
 * @param device_addr Device address
 * @param reg_addr Register address
 * @param value Register value
 * @param buffer Output buffer
 * @return Frame length
 */
uint16_t lm8_build_write_single_request(uint8_t device_addr, uint16_t reg_addr,
                                         uint16_t value, uint8_t *buffer);

/**
 * Build write multiple registers request
 * @param device_addr Device address
 * @param reg_addr Starting register address
 * @param reg_count Number of registers
 * @param values Register values array
 * @param buffer Output buffer
 * @return Frame length
 */
uint16_t lm8_build_write_multi_request(uint8_t device_addr, uint16_t reg_addr,
                                        uint16_t reg_count, const uint16_t *values,
                                        uint8_t *buffer);

/**
 * Parse Modbus response
 * @param buffer Response buffer
 * @param length Buffer length
 * @param response Output response structure
 * @return true if valid response
 */
bool lm8_parse_response(const uint8_t *buffer, uint16_t length,
                        lm8_modbus_response_t *response);

/**
 * Convert float weight to Modbus format (2 words)
 * @param weight Weight value
 * @param high_word Output high word (integer part)
 * @param low_word Output low word (decimal part)
 */
void lm8_float_to_modbus(float weight, uint16_t *high_word, uint16_t *low_word);

/**
 * Convert Modbus format to float weight
 * @param high_word High word (integer part)
 * @param low_word Low word (decimal part)
 * @return Weight value
 */
float lm8_modbus_to_float(uint16_t high_word, uint16_t low_word);

/**
 * Read current weight (PV)
 * @param device_addr Device address
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_read_weight(uint8_t device_addr, uint8_t *buffer);

/**
 * Read alarm value
 * @param device_addr Device address
 * @param alarm_num Alarm number (1, 2, or 3)
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_read_alarm(uint8_t device_addr, uint8_t alarm_num, uint8_t *buffer);

/**
 * Write alarm value
 * @param device_addr Device address
 * @param alarm_num Alarm number (1, 2, or 3)
 * @param value Alarm value
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_write_alarm(uint8_t device_addr, uint8_t alarm_num, 
                         float value, uint8_t *buffer);

/**
 * Set alarm mode (High/Low)
 * @param device_addr Device address
 * @param alarm_num Alarm number (1, 2, or 3)
 * @param mode Alarm mode
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_set_alarm_mode(uint8_t device_addr, uint8_t alarm_num,
                            lm8_alarm_mode_t mode, uint8_t *buffer);

/**
 * Clear tare weight
 * @param device_addr Device address
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_clear_tare(uint8_t device_addr, uint8_t *buffer);

/**
 * Set weight unit
 * @param device_addr Device address
 * @param unit Weight unit
 * @param buffer Output buffer for request
 * @return Frame length
 */
uint16_t lm8_set_unit(uint8_t device_addr, lm8_unit_t unit, uint8_t *buffer);

/**
 * Extract weight value from response
 * @param response Response structure
 * @return Weight value (or 0.0 on error)
 */
float lm8_extract_weight(const lm8_modbus_response_t *response);

#endif // LM8_MODBUS_H
