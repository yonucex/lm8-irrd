# LM8-IRRD Modbus Register Map Reference

## Quick Reference Card

### การอ่านค่าน้ำหนัก (Read Weight)
```
Request:  01 03 00 62 00 02 65 D5
Response: 01 03 04 [HIGH_H] [HIGH_L] [LOW_H] [LOW_L] [CRC_L] [CRC_H]

น้ำหนัก = HIGH_WORD + (LOW_WORD / 65536)
```

### การล้าง Tare (Clear Tare)
```
Request: 01 10 00 10 00 02 04 00 00 00 00 [CRC_L] [CRC_H]
```

### การตั้งค่า Alarm
```
Request: 01 10 [ADDR_H] [ADDR_L] 00 02 04 [HIGH_H] [HIGH_L] [LOW_H] [LOW_L] [CRC_L] [CRC_H]

Alarm 1: ADDR = 0x0000
Alarm 2: ADDR = 0x0004
Alarm 3: ADDR = 0x0008
```

## Complete Register Map

| พารามิเตอร์ | Address (HEX) | Size | คำอธิบาย | Default | R/W | หน่วย |
|------------|---------------|------|----------|---------|-----|-------|
| **น้ำหนักและค่าวัด** |
| PV | 0x0062 | 2 words | น้ำหนักปัจจุบัน | - | R | kg/g/T |
| PVF | 0x0010 | 2 words | น้ำหนัก Tare | 0 | R/W | kg/g/T |
| **Alarm 1** |
| AL1 | 0x0000 | 2 words | ค่าตั้ง Alarm 1 | 0 | R/W | kg/g/T |
| AM1 | 0x0003 | 1 word | โหมด Alarm 1 (0=L, 1=H) | 0 | R/W | - |
| **Alarm 2** |
| AL2 | 0x0004 | 2 words | ค่าตั้ง Alarm 2 | 0 | R/W | kg/g/T |
| AM2 | 0x0007 | 1 word | โหมด Alarm 2 (0=L, 1=H) | 0 | R/W | - |
| **Alarm 3** |
| AL3 | 0x0008 | 2 words | ค่าตั้ง Alarm 3 | 0 | R/W | kg/g/T |
| AM3 | 0x000B | 1 word | โหมด Alarm 3 (0=L, 1=H) | 0 | R/W | - |
| **การตั้งค่าทั่วไป** |
| HY1 | 0x000C | 1 word | Hysteresis | 1.0 | R/W | - |
| Add | 0x000F | 1 word | ID Address (1-250) | 1 | R/W | - |
| USP | 0x0014 | 2 words | น้ำหนักสอบเทียบ | 100 | R/W | kg/g/T |
| dp | 0x0017 | 1 word | จุดทศนิยม (0-3) | 2 | R/W | - |
| SFt | 0x0018 | 1 word | Digital Filter (0-20) | 1 | R/W | - |
| **Transmit Output** |
| TRL | 0x001C | 2 words | ค่าต่ำสุด Output | 0 | R/W | kg/g/T |
| TRH | 0x0020 | 2 words | ค่าสูงสุด Output | 100 | R/W | kg/g/T |
| **อื่นๆ** |
| Unt | 0x0023 | 1 word | หน่วย (0=g, 1=kg, 2=T) | 1 | R/W | - |
| LCK | 0x0024 | 1 word | Parameter Lock | 0 | R/W | - |

## Data Format

### 2-Word Float Format
```
Word 1 (High): Integer part
Word 2 (Low):  Decimal part (0-65535 = 0.0-0.99998)

ตัวอย่าง: 100.5
  High Word: 0x0064 (100)
  Low Word:  0x8000 (32768/65536 = 0.5)
  
ค่าลบ: ใช้ Two's complement
  -50.25
  High Word: 0xFFCD
  Low Word:  0xC000
```

### Alarm Modes
```
0 = Low Output
    - Active: weight < AL
    - Inactive: weight > AL + HY

1 = High Output
    - Active: weight > AL
    - Inactive: weight < AL - HY
```

### Decimal Point Settings
```
0 = 0000  (no decimal)
1 = 000.0 (1 decimal)
2 = 00.00 (2 decimals)
3 = 0.000 (3 decimals)
```

## Modbus Function Codes

| Code | ชื่อ | การใช้งาน |
|------|------|----------|
| 0x03 | Read Holding Registers | อ่านค่าพารามิเตอร์ |
| 0x06 | Write Single Register | เขียนค่า 1 register |
| 0x10 | Write Multiple Registers | เขียนค่าหลาย registers |

## Error Codes

| Code | คำอธิบาย |
|------|----------|
| 0x01 | Illegal Function |
| 0x02 | Illegal Data Address |
| 0x03 | Illegal Data Value |
| 0x04 | Slave Device Failure |

## Communication Settings

| Parameter | Value |
|-----------|-------|
| Baud Rate | 9600 หรือ 19200 bps |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |
| Protocol | Modbus RTU |

## CRC16 Calculation

```c
uint16_t crc = 0xFFFF;
for (each byte in message) {
    crc = crc ^ byte;
    for (8 bits) {
        if (crc & 0x0001) {
            crc = (crc >> 1) ^ 0xA001;
        } else {
            crc = crc >> 1;
        }
    }
}
// CRC bytes sent in Little Endian order
```

## ตัวอย่างการคำนวณ

### Example 1: อ่านน้ำหนัก 28054.2888 kg

**Response Frame:**
```
01 03 04 6D 96 49 F3 71 66
```

**การแปลงค่า:**
```
High Word = 0x6D96 = 28054
Low Word  = 0x49F3 = 18931
Weight = 28054 + (18931 / 65536) = 28054.2888 kg
```

### Example 2: เขียนค่า Alarm 1 = 100.5 kg

**Request Frame:**
```
01 10 00 00 00 02 04 00 64 80 00 D3 B0
│  │  │     │     │  │           │
│  │  │     │     │  └─ Data (High=0x0064, Low=0x8000)
│  │  │     │     └─ Byte count (4)
│  │  │     └─ Register count (2)
│  │  └─ Address (0x0000)
│  └─ Function (0x10)
└─ Device ID (0x01)
```

## Library Constants Reference

```c
// Register Addresses
#define LM8_REG_PV     0x0062  // Weight
#define LM8_REG_AL1    0x0000  // Alarm 1
#define LM8_REG_AL2    0x0004  // Alarm 2
#define LM8_REG_AL3    0x0008  // Alarm 3
#define LM8_REG_HY1    0x000C  // Hysteresis
#define LM8_REG_PVF    0x0010  // Tare

// Alarm Modes
typedef enum {
    LM8_ALARM_LOW = 0,
    LM8_ALARM_HIGH = 1
} lm8_alarm_mode_t;

// Weight Units
typedef enum {
    LM8_UNIT_GRAM = 0,
    LM8_UNIT_KG = 1,
    LM8_UNIT_TON = 2
} lm8_unit_t;
```

## ข้อควรระวัง

1. **Timeout**: ตั้งค่า timeout อย่างน้อย 100ms สำหรับการรับข้อมูล
2. **Delay**: ให้มีช่วงห่างระหว่างคำสั่งอย่างน้อย 50ms
3. **CRC**: ตรวจสอบ CRC ทุกครั้งก่อนประมวลผลข้อมูล
4. **Address**: Device Address ต้องตรงกับที่ตั้งค่าในเครื่อง LM8
5. **Float Precision**: การแปลง float อาจมีความคลาดเคลื่อนเล็กน้อย

## Tips & Tricks

### เพิ่มความเสถียร
```c
// เพิ่ม delay หลังส่ง
lm8_serial_send(fd, buffer, len);
usleep(50000);  // 50ms

// Flush buffer ก่อนรับ
lm8_serial_flush(fd);
int rx_len = lm8_serial_receive(fd, rx_buffer, max_len);
```

### ตรวจสอบการเชื่อมต่อ
```c
// Ping device โดยอ่านค่า Address
uint8_t tx_buffer[8];
uint16_t tx_len = lm8_build_read_request(device_addr, LM8_REG_ADD, 1, tx_buffer);
// ถ้าได้รับ response แสดงว่าเชื่อมต่อได้
```

### Retry Mechanism
```c
int retry = 3;
while (retry-- > 0) {
    if (send_and_receive()) {
        break;  // สำเร็จ
    }
    usleep(100000);  // รอ 100ms ก่อน retry
}
```
