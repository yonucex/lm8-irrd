# คู่มือเริ่มต้นใช้งานด่วน LM8-IRRD Modbus Library

## ภาพรวม

Library นี้ช่วยให้คุณสามารถควบคุมเครื่องชั่งน้ำหนัก LM8-IRRD ผ่าน Modbus RTU Protocol ได้อย่างง่ายดาย

## ไฟล์ในโปรเจค

```
lm8_modbus.h         - Header ของ Modbus library
lm8_modbus.c         - Implementation ของ Modbus protocol
lm8_serial.h         - Header สำหรับ Serial Port
lm8_serial.c         - Implementation ของ Serial Port (Linux)
example_usage.c      - ตัวอย่างการใช้งานแบบง่าย
lm8_controller.c     - โปรแกรมควบคุมจริงที่ใช้ Serial Port
Makefile             - สำหรับ compile
README.md            - เอกสารภาษาอังกฤษ
```

## การติดตั้งและคอมไพล์

### 1. Compile Library

```bash
make
```

หลังจาก compile สำเร็จจะได้ไฟล์:
- `liblm8_modbus.a` - Static library
- `example_usage` - โปรแกรมตัวอย่าง
- `lm8_controller` - โปรแกรมควบคุมจริง

### 2. ทดสอบโปรแกรมตัวอย่าง

```bash
./example_usage
```

### 3. ใช้งานโปรแกรมควบคุมจริง

```bash
# แก้ไขไฟล์ lm8_controller.c กำหนด Serial Port ก่อน
# #define SERIAL_PORT "/dev/ttyUSB0"  // เปลี่ยนเป็น port ของคุณ

# Compile ใหม่
make

# รันโปรแกรม (ต้องมีสิทธิ์ root หรืออยู่ใน dialout group)
sudo ./lm8_controller

# หรือใช้แบบ command line
sudo ./lm8_controller read          # อ่านค่าน้ำหนัก
sudo ./lm8_controller monitor       # ติดตามค่าน้ำหนักแบบต่อเนื่อง
```

## การเชื่อมต่ออุปกรณ์

### การต่อสาย RS232

```
LM8-IRRD          USB-to-RS232
-----------       -------------
TXD (ขา 2)   -->  RXD
RXD (ขา 3)   <--  TXD
GND (ขา 5)   ---  GND
```

### การต่อสาย RS485

```
LM8-IRRD          USB-to-RS485
-----------       -------------
A+ (ขา 7)    -->  A+
B- (ขา 8)    <--  B-
GND          ---  GND
```

## ตัวอย่างโค้ดพื้นฐาน

### อ่านค่าน้ำหนัก

```c
#include "lm8_modbus.h"
#include "lm8_serial.h"

int main() {
    // เปิด Serial Port
    lm8_serial_config_t config = {
        .port = "/dev/ttyUSB0",
        .baudrate = 9600,
        .data_bits = 8,
        .stop_bits = 1,
        .parity = 'N',
        .timeout_ms = 1000
    };
    
    int serial_fd = lm8_serial_init(&config);
    
    // อ่านค่าน้ำหนัก
    uint8_t tx_buffer[256];
    uint8_t rx_buffer[256];
    
    uint16_t tx_len = lm8_read_weight(0x01, tx_buffer);
    lm8_serial_send(serial_fd, tx_buffer, tx_len);
    
    int rx_len = lm8_serial_receive(serial_fd, rx_buffer, sizeof(rx_buffer));
    
    lm8_modbus_response_t response;
    if (lm8_parse_response(rx_buffer, rx_len, &response)) {
        float weight = lm8_extract_weight(&response);
        printf("น้ำหนัก: %.2f kg\n", weight);
    }
    
    lm8_serial_close(serial_fd);
    return 0;
}
```

### ตั้งค่า Alarm

```c
// ตั้งค่า Alarm 1 ที่ 100 kg
float alarm_value = 100.0;
uint16_t tx_len = lm8_write_alarm(0x01, 1, alarm_value, tx_buffer);
lm8_serial_send(serial_fd, tx_buffer, tx_len);

// ตั้งโหมดเป็น High
tx_len = lm8_set_alarm_mode(0x01, 1, LM8_ALARM_HIGH, tx_buffer);
lm8_serial_send(serial_fd, tx_buffer, tx_len);
```

### ล้างค่า Tare

```c
uint16_t tx_len = lm8_clear_tare(0x01, tx_buffer);
lm8_serial_send(serial_fd, tx_buffer, tx_len);
```

## การตั้งค่า Serial Port

### ตรวจสอบ Serial Port ที่มี

```bash
ls /dev/ttyUSB*
ls /dev/ttyS*
```

### เพิ่มสิทธิ์การใช้งาน Serial Port

```bash
# เพิ่ม user เข้า dialout group
sudo usermod -a -G dialout $USER

# Log out และ log in ใหม่
```

### ตรวจสอบการเชื่อมต่อ

```bash
# ดูข้อมูล Serial Port
dmesg | grep tty

# ทดสอบด้วย minicom
sudo minicom -D /dev/ttyUSB0 -b 9600
```

## ฟังก์ชันที่ใช้บ่อย

| ฟังก์ชัน | คำอธิบาย |
|----------|----------|
| `lm8_read_weight()` | อ่านค่าน้ำหนักปัจจุบัน |
| `lm8_write_alarm()` | ตั้งค่า Alarm |
| `lm8_set_alarm_mode()` | ตั้งโหมด Alarm (High/Low) |
| `lm8_clear_tare()` | ล้างค่า Tare |
| `lm8_set_unit()` | ตั้งหน่วยน้ำหนัก |

## การแก้ปัญหา

### ไม่สามารถเปิด Serial Port ได้

```bash
# ตรวจสอบว่า port มีอยู่จริง
ls -l /dev/ttyUSB0

# ตรวจสอบสิทธิ์
sudo chmod 666 /dev/ttyUSB0

# หรือรันด้วย sudo
sudo ./lm8_controller
```

### ไม่ได้รับข้อมูลตอบกลับ

1. ตรวจสอบการต่อสาย
2. ตรวจสอบ Baud Rate (9600 หรือ 19200)
3. ตรวจสอบ Device Address (ปกติคือ 01)
4. เพิ่ม timeout ให้มากขึ้น

### CRC Error

1. ตรวจสอบความเสถียรของสายสัญญาณ
2. ลดความเร็ว Baud Rate
3. เพิ่ม Delay ระหว่างการส่งและรับ

## พารามิเตอร์ที่สำคัญ

### Device Address
- ค่าเริ่มต้น: 0x01
- เปลี่ยนได้จากเมนูเครื่อง LM8

### Baud Rate
- รองรับ: 9600, 19200 bps
- ตั้งค่าจากเมนูเครื่อง LM8

### หน่วยน้ำหนัก
- 0 = กรัม (g)
- 1 = กิโลกรัม (Kg)
- 2 = ตัน (T)

## การใช้งาน Library ในโปรเจคของคุณ

### 1. คอมไพล์เป็น Static Library

```bash
make
```

### 2. นำไปใช้ในโปรเจค

```bash
# Compile โปรแกรมของคุณ
gcc -o myapp myapp.c -L. -llm8_modbus -lm

# หรือระบุไฟล์ .c โดยตรง
gcc -o myapp myapp.c lm8_modbus.c lm8_serial.c -lm
```

### 3. Include Header

```c
#include "lm8_modbus.h"
#include "lm8_serial.h"
```

## ตัวอย่างการนำไปใช้งาน

### 1. ระบบชั่งน้ำหนักอัตโนมัติ

```c
while (1) {
    float weight = read_current_weight();
    
    if (weight > UPPER_LIMIT) {
        trigger_alarm();
        stop_feeding();
    } else if (weight < LOWER_LIMIT) {
        start_feeding();
    }
    
    sleep(1);
}
```

### 2. Data Logger

```c
FILE *fp = fopen("weight_log.csv", "a");

while (running) {
    float weight = read_current_weight();
    time_t now = time(NULL);
    
    fprintf(fp, "%ld,%.4f\n", now, weight);
    fflush(fp);
    
    sleep(5);
}

fclose(fp);
```

### 3. Web API

```c
// ใช้ร่วมกับ HTTP server library (เช่น libmicrohttpd)
// GET /api/weight
float weight = read_current_weight();
json_response = sprintf("{\"weight\": %.2f}", weight);
return json_response;
```

## การพัฒนาต่อยอด

### ขั้นตอนการเพิ่มฟังก์ชันใหม่

1. เพิ่ม function prototype ใน `lm8_modbus.h`
2. เขียน implementation ใน `lm8_modbus.c`
3. ทดสอบใน `example_usage.c`
4. Compile และทดสอบ

### ตัวอย่างการเพิ่มฟังก์ชัน

```c
// ใน lm8_modbus.h
uint16_t lm8_read_custom_param(uint8_t device_addr, 
                               uint16_t reg_addr, 
                               uint8_t *buffer);

// ใน lm8_modbus.c
uint16_t lm8_read_custom_param(uint8_t device_addr, 
                               uint16_t reg_addr, 
                               uint8_t *buffer)
{
    return lm8_build_read_request(device_addr, reg_addr, 2, buffer);
}
```

## ข้อมูลเพิ่มเติม

- Manual LM8-IRRD: อ่านจาก PDF ที่แนบมา
- Modbus Protocol: https://www.modbus.org/
- MYPIN Website: www.mypinchina.com

## การติดต่อสอบถาม

หากมีปัญหาหรือข้อสงสัย:
1. ตรวจสอบ README.md สำหรับรายละเอียดเพิ่มเติม
2. ดูตัวอย่างโค้ดใน example_usage.c
3. ทดสอบด้วย lm8_controller แบบ interactive

---

**หมายเหตุ**: Library นี้พัฒนาจาก LM8-IRRD Instruction Manual และทดสอบกับ Linux platform
