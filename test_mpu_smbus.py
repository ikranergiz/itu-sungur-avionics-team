import smbus
import time

bus = smbus.SMBus(1)
DEVICE_ADDRESS = 0x68
MAG_ADDRESS = 0x0C

# MPU9250 Uyandırma ve Konfigürasyon
bus.write_byte_data(DEVICE_ADDRESS, 0x6B, 0x00)  # Wake up
bus.write_byte_data(DEVICE_ADDRESS, 0x1B, 0x18)  # Gyro ±2000 dps
bus.write_byte_data(DEVICE_ADDRESS, 0x1C, 0x18)  # Accel ±16g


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

def convert_accel(raw): return raw / 2048.0 * 9.80665  # ±16g
def convert_gyro(raw): return raw / 16.4  # ±2000 dps


# Ana döngü
while True:
    
    # Accel ve Gyro
    ax = convert_accel(read_word_2c(0x3B))
    ay = convert_accel(read_word_2c(0x3D))
    az = convert_accel(read_word_2c(0x3F))
    gx = convert_gyro(read_word_2c(0x43))
    gy = convert_gyro(read_word_2c(0x45))
    gz = convert_gyro(read_word_2c(0x47))

    print(f"Accel: {ax:.2f}, {ay:.2f}, {az:.2f} m/s² | "
            f"Gyro: {gx:.2f}, {gy:.2f}, {gz:.2f} °/s | ")
    time.sleep(0.5)
