import smbus
import time

bus = smbus.SMBus(1)
DEVICE_ADDRESS = 0x68
MAG_ADDRESS = 0x0C

# MPU9250 Uyandırma ve Konfigürasyon
bus.write_byte_data(DEVICE_ADDRESS, 0x6B, 0x00)  # Wake up
bus.write_byte_data(DEVICE_ADDRESS, 0x1B, 0x18)  # Gyro ±2000 dps
bus.write_byte_data(DEVICE_ADDRESS, 0x1C, 0x18)  # Accel ±16g

# Bypass modunu etkinleştir (AK8963'ye doğrudan erişim için)
bus.write_byte_data(DEVICE_ADDRESS, 0x6A, 0x00)  # USER_CTRL - Disable master mode
bus.write_byte_data(DEVICE_ADDRESS, 0x37, 0x02)  # INT_PIN_CFG - Enable bypass mode

# Manyetometre (AK8963) yapılandırması
def init_mag():
    try:
        bus.write_byte_data(MAG_ADDRESS, 0x0A, 0x00)  # Power-down mode
        time.sleep(0.01)
        bus.write_byte_data(MAG_ADDRESS, 0x0A, 0x16)  # Continuous measurement mode 2 (100Hz, 16-bit)
        time.sleep(0.01)
        print("Magnetometer initialized.")
    except OSError as e:
        print("Magnetometer init failed:", e)

init_mag()

# Veri okuma fonksiyonları
def read_word_2c(reg):
    high = bus.read_byte_data(DEVICE_ADDRESS, reg)
    low = bus.read_byte_data(DEVICE_ADDRESS, reg + 1)
    val = (high << 8) | low
    if val >= 0x8000:
        val -= 65536
    return val

def read_mag_word(reg):
    try:
        low = bus.read_byte_data(MAG_ADDRESS, reg)
        high = bus.read_byte_data(MAG_ADDRESS, reg + 1)
        val = (high << 8) | low
        if val >= 0x8000:
            val -= 65536
        return val
    except OSError:
        return None
def read_magnetometer(bus, AK8963_address=0x0C):
    # Status 1 kontrolü (data ready)
    status = bus.read_byte_data(AK8963_address, 0x02)
    if status & 0x01:
        data = bus.read_i2c_block_data(AK8963_address, 0x03, 7)
        x = data[1] << 8 | data[0]
        y = data[3] << 8 | data[2]
        z = data[5] << 8 | data[4]
        return x, y, z
    else:
        return None

def convert_accel(raw): return raw / 2048.0 * 9.80665  # ±16g
def convert_gyro(raw): return raw / 16.4  # ±2000 dps
who_am_i = bus.read_byte_data(0x0C, 0x00)
print(f"AK8963 WHO_AM_I: 0x{who_am_i:02X}")
# 0x48 olmalı


# Ana döngü
while True:
    try:
        # Accel ve Gyro
        ax = convert_accel(read_word_2c(0x3B))
        ay = convert_accel(read_word_2c(0x3D))
        az = convert_accel(read_word_2c(0x3F))
        gx = convert_gyro(read_word_2c(0x43))
        gy = convert_gyro(read_word_2c(0x45))
        gz = convert_gyro(read_word_2c(0x47))

        # Magnetometre
        mx = read_mag_word(0x03)
        my = read_mag_word(0x05)
        mz = read_mag_word(0x07)

        if mx is not None:
            print(f"Accel: {ax:.2f}, {ay:.2f}, {az:.2f} m/s² | "
                  f"Gyro: {gx:.2f}, {gy:.2f}, {gz:.2f} °/s | "
                  f"Mag: {mx}, {my}, {mz}")
        else:
            print(f"Accel: {ax:.2f}, {ay:.2f}, {az:.2f} m/s² | "
                  f"Gyro: {gx:.2f}, {gy:.2f}, {gz:.2f} °/s | "
                  f"Mag: Not Ready")
        time.sleep(0.5)
    except Exception as e:
        print("Error reading sensor:", e)
        time.sleep(1)
