# LM8-IRRD Modbus Library - สรุปโปรเจค

## 📦 ไฟล์ที่ได้รับ

### ไฟล์ซอร์สโค้ด (Source Files)
1. **lm8_modbus.h** (6.0 KB) - Header file หลักสำหรับ Modbus protocol
2. **lm8_modbus.c** (9.7 KB) - Implementation ของ Modbus protocol
3. **lm8_serial.h** (1.8 KB) - Header file สำหรับ Serial Port
4. **lm8_serial.c** (4.8 KB) - Implementation ของ Serial Port (Linux)

### ตัวอย่างการใช้งาน (Examples)
5. **example_usage.c** (5.5 KB) - ตัวอย่างการใช้งานแบบง่าย (ไม่ต้องใช้ serial port จริง)
6. **lm8_controller.c** (7.4 KB) - โปรแกรมควบคุมจริงพร้อม Serial Port

### เอกสารประกอบ (Documentation)
7. **README.md** (8.3 KB) - เอกสารหลักภาษาอังกฤษ
8. **QUICKSTART_TH.md** (9.3 KB) - คู่มือเริ่มต้นใช้งานด่วนภาษาไทย
9. **REGISTER_MAP.md** (6.7 KB) - ตารางข้อมูล Modbus Register แบบละเอียด
10. **CHANGELOG.md** (3.3 KB) - บันทึกการเปลี่ยนแปลง

### ไฟล์สนับสนุน (Support Files)
11. **Makefile** (1.8 KB) - สำหรับคอมไพล์โปรเจค
12. **LICENSE** (1.1 KB) - MIT License
13. **.gitignore** - สำหรับ Git repository

## 🚀 เริ่มต้นใช้งานเร็ว

### ขั้นตอนที่ 1: Compile

```bash
make
```

### ขั้นตอนที่ 2: ทดสอบ

```bash
# ทดสอบแบบไม่ใช้ serial port จริง
./example_usage

# ใช้กับ serial port จริง (ต้องแก้ไข SERIAL_PORT ก่อน)
sudo ./lm8_controller
```

## 📚 โครงสร้างของ Library

```
LM8-IRRD Modbus Library
│
├── Core Modbus Protocol (lm8_modbus.c/h)
│   ├── CRC16 calculation
│   ├── Request builder (Read/Write)
│   ├── Response parser
│   └── Data conversion (Float ↔ Modbus)
│
├── Serial Port (lm8_serial.c/h)
│   ├── Port initialization
│   ├── Send/Receive
│   ├── RS232/RS485 support
│   └── Timeout handling
│
└── Applications
    ├── Example (demo library functions)
    └── Controller (real-world usage)
```

## 🔧 ฟังก์ชันหลักที่ต้องรู้

### 1. การเชื่อมต่อ Serial Port
```c
lm8_serial_config_t config = {
    .port = "/dev/ttyUSB0",
    .baudrate = 9600,
    .data_bits = 8,
    .stop_bits = 1,
    .parity = 'N',
    .timeout_ms = 1000
};
int fd = lm8_serial_init(&config);
```

### 2. อ่านค่าน้ำหนัก
```c
uint8_t buffer[256];
uint16_t len = lm8_read_weight(device_addr, buffer);
lm8_serial_send(fd, buffer, len);

// รับและแปลงข้อมูล
lm8_serial_receive(fd, rx_buffer, sizeof(rx_buffer));
lm8_modbus_response_t response;
lm8_parse_response(rx_buffer, rx_len, &response);
float weight = lm8_extract_weight(&response);
```

### 3. ตั้งค่า Alarm
```c
uint16_t len = lm8_write_alarm(device_addr, 1, 100.5, buffer);
lm8_serial_send(fd, buffer, len);
```

### 4. ล้าง Tare
```c
uint16_t len = lm8_clear_tare(device_addr, buffer);
lm8_serial_send(fd, buffer, len);
```

## 📊 Modbus Register ที่สำคัญ

| Register | Address | คำอธิบาย | R/W |
|----------|---------|----------|-----|
| PV | 0x0062 | น้ำหนักปัจจุบัน | R |
| AL1 | 0x0000 | Alarm 1 | R/W |
| AL2 | 0x0004 | Alarm 2 | R/W |
| AL3 | 0x0008 | Alarm 3 | R/W |
| PVF | 0x0010 | Tare | R/W |
| Unt | 0x0023 | หน่วย (0=g, 1=Kg, 2=T) | R/W |

## 🔌 การต่อสายอุปกรณ์

### RS232
```
LM8 → USB-to-RS232
TXD (2) → RXD
RXD (3) → TXD
GND (5) → GND
```

### RS485
```
LM8 → USB-to-RS485
A+ (7) → A+
B- (8) → B-
GND → GND
```

## ⚙️ การตั้งค่าที่ต้องเช็ค

1. **Serial Port**: `/dev/ttyUSB0` หรือ `/dev/ttyS0`
2. **Baud Rate**: 9600 หรือ 19200 (ตามที่ตั้งในเครื่อง LM8)
3. **Device Address**: 0x01 (ปกติ)
4. **Permissions**: ต้องอยู่ใน dialout group หรือรันด้วย sudo

## 🎯 Use Cases

### 1. ระบบชั่งน้ำหนักอัตโนมัติ
- อ่านค่าน้ำหนักต่อเนื่อง
- ควบคุมการให้วัตถุดิบตาม Alarm
- บันทึกข้อมูลเป็น log file

### 2. Quality Control
- ตรวจสอบน้ำหนักผลิตภัณฑ์
- แจ้งเตือนเมื่อน้ำหนักไม่ได้มาตรฐาน
- บันทึกข้อมูลสถิติ

### 3. Data Logger
- เก็บข้อมูลน้ำหนักลง database
- สร้างกราฟแสดงแนวโน้ม
- Export เป็น CSV

### 4. Integration
- เชื่อมต่อกับ PLC
- ส่งข้อมูลผ่าน MQTT
- REST API สำหรับ Web/Mobile

## 📖 เอกสารที่ควรอ่าน

1. **QUICKSTART_TH.md** - เริ่มต้นใช้งานแบบละเอียด
2. **REGISTER_MAP.md** - ข้อมูล Modbus Register ทั้งหมด
3. **README.md** - เอกสารภาษาอังกฤษ
4. **example_usage.c** - ตัวอย่างโค้ดทุกฟังก์ชัน

## 🐛 การแก้ปัญหาเบื้องต้น

### ปัญหา: เปิด Serial Port ไม่ได้
```bash
# เช็ค port
ls -l /dev/ttyUSB0

# เพิ่มสิทธิ์
sudo usermod -a -G dialout $USER
# จากนั้น log out แล้ว log in ใหม่
```

### ปัญหา: ไม่ได้รับข้อมูล
- เช็คการต่อสาย
- เช็ค Baud Rate
- เช็ค Device Address
- เพิ่ม timeout

### ปัญหา: CRC Error
- ลด Baud Rate
- เพิ่ม delay ระหว่างส่ง-รับ
- เช็คคุณภาพสาย

## 💡 Tips & Best Practices

1. **Delay ระหว่างคำสั่ง**: ให้มีอย่างน้อย 50ms
2. **Timeout**: ตั้งอย่างน้อย 100ms
3. **Retry**: ทำ retry 3 ครั้งถ้าไม่สำเร็จ
4. **Flush Buffer**: flush serial port ก่อนรับข้อมูลใหม่
5. **Error Handling**: ตรวจสอบ return value ทุกครั้ง

## 🔄 การพัฒนาต่อยอด

### ตัวอย่างการเพิ่มฟังก์ชัน
```c
// 1. เพิ่มใน lm8_modbus.h
uint16_t lm8_my_function(uint8_t addr, uint8_t *buffer);

// 2. เขียนใน lm8_modbus.c
uint16_t lm8_my_function(uint8_t addr, uint8_t *buffer) {
    return lm8_build_read_request(addr, MY_REG_ADDR, 2, buffer);
}

// 3. ทดสอบ
```

## 📞 ข้อมูลติดต่อ

- **Manual**: ดูจาก PDF ที่แนบมา (LM8-IRRD.pdf)
- **MYPIN**: www.mypinchina.com
- **Email**: sale@mypinchina.com
- **WeChat**: 86-18689341985

## 📝 License

MIT License - ใช้งานได้ฟรี แก้ไขได้ แจกจ่ายได้ ทั้งโครงการส่วนตัวและเชิงพาณิชย์

## ⭐ สรุป

Library นี้ให้ความสามารถในการ:
- ✅ อ่านค่าน้ำหนักจาก LM8-IRRD
- ✅ ควบคุม Alarm ทั้ง 3 ตัว
- ✅ ล้างค่า Tare
- ✅ ตั้งค่าพารามิเตอร์ต่างๆ
- ✅ รองรับ RS232/RS485
- ✅ ใช้งานง่าย มี example ครบ
- ✅ เอกสารภาษาไทยและอังกฤษ
- ✅ Open source (MIT License)

---

**เริ่มต้นได้ทันทีด้วยคำสั่ง:**
```bash
make
./example_usage
```

**ขอให้ใช้งานสนุก! 🎉**
