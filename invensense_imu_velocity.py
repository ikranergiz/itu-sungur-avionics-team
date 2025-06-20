import smbus
import time
import math

# I2C üzerinden haberleşme başlatılıyor
bus = smbus.SMBus(1)

# MPU9250'nin ivmeölçer ve jiroskop adresi
IMU_ADDR = 0x68

# Manyetometre (AK8963) adresi
MAG_ADDR = 0x0C

# MPU9250'deki bazı register adresleri
PWR_MGMT_1 = 0x6B          # Güç yönetimi register'ı
ACCEL_XOUT_H = 0x3B        # İvmeölçer verilerinin başlangıç adresi
GYRO_XOUT_H = 0x43         # Jiroskop verilerinin başlangıç adresi

# Manyetometre için registerlar
MAG_XOUT_L = 0x03          # Manyetometre verilerinin başlangıç adresi (X düşük byte)
CNTL = 0x0A                # Manyetometre kontrol register'ı
ST1 = 0x02                 # Manyetometre data ready register'ı

# MPU9250’yi uyandırıyorum
bus.write_byte_data(IMU_ADDR, PWR_MGMT_1, 0)

# Manyetometreyi 100Hz ve 16-bit çözünürlükte başlatıyorum
bus.write_byte_data(MAG_ADDR, CNTL, 0x16)

# IMU'dan iki byte'lık veriyi okuyup signed integer'a çeviriyorum
def read_raw_data(addr):
    high = bus.read_byte_data(IMU_ADDR, addr)
    low = bus.read_byte_data(IMU_ADDR, addr + 1)
    value = (high << 8) | low
    if value > 32768:
        value -= 65536
    return value

# Manyetometreden 16-bit veriyi oku ve birim çevirimi yap
def read_mag_16bit(low_addr):
    low = bus.read_byte_data(MAG_ADDR, low_addr)
    high = bus.read_byte_data(MAG_ADDR, low_addr + 1)
    value = (high << 8) | low
    if value > 32768:
        value -= 65536
    return value * 0.15  # 0.15 µT/LSB olarak kabul ettim (kabaca)

# Manyetometreden X, Y, Z verilerini çek
def read_magnetometer():
    # Data hazırsa oku
    if bus.read_byte_data(MAG_ADDR, ST1) & 0x01:
        x = read_mag_16bit(MAG_XOUT_L)
        y = read_mag_16bit(MAG_XOUT_L + 2)
        z = read_mag_16bit(MAG_XOUT_L + 4)
        return x, y, z
    return None, None, None

# Sensörlerin scale faktörleri (datasheet'ten)
ACCEL_SCALE = 16384.0  # ±2g için LSB/g
GYRO_SCALE = 131.0     # ±250°/s için LSB/(°/s)

# Hız vektörlerinin başlangıcı (m/s cinsinden)
vx = vy = vz = 0

# Başlangıç yönelim açıları
pitch = roll = yaw = 0

# Zaman takibi için
prev_time = time.time()

print("IMU + Manyetometre ile hız ölçümüne başlandı...")

try:
    while True:
        # Zaman farkını hesapla
        curr_time = time.time()
        dt = curr_time - prev_time
        prev_time = curr_time

        # --- IVME VERİLERİ ---
        ax = read_raw_data(ACCEL_XOUT_H) / ACCEL_SCALE * 9.81
        ay = read_raw_data(ACCEL_XOUT_H + 2) / ACCEL_SCALE * 9.81
        az = read_raw_data(ACCEL_XOUT_H + 4) / ACCEL_SCALE * 9.81

        # --- JİROSKOP VERİLERİ ---
        gx = read_raw_data(GYRO_XOUT_H) / GYRO_SCALE
        gy = read_raw_data(GYRO_XOUT_H + 2) / GYRO_SCALE
        gz = read_raw_data(GYRO_XOUT_H + 4) / GYRO_SCALE

        # --- MANYETOMETRE VERİSİ ---
        mx, my, mz = read_magnetometer()
        if mx is not None:
            # Manyetometre ile yaw (pusula yönü) açısını güncelliyorum
            yaw = math.degrees(math.atan2(my, mx))

        # --- JİROSKOPLA PITCH VE ROLL GÜNCELLEME ---
        pitch += gx * dt  # x ekseni etrafında dönme (tilt)
        roll += gy * dt   # y ekseni etrafında dönme

        # Açılar radyana çevriliyor çünkü trigonometrik fonksiyonlar rad ile çalışır
        pitch_rad = math.radians(pitch)
        roll_rad = math.radians(roll)
        yaw_rad = math.radians(yaw)

        # --- IVMEYİ DÜNYA KOORDİNATINA DÖNÜŞTÜR ---
        # Bu dönüşümde yönelim açılarından faydalanarak ölçülen ivmeyi dünya eksenine aktarıyorum
        ax_world = ax * math.cos(pitch_rad) + az * math.sin(pitch_rad)
        ay_world = ay * math.cos(roll_rad) + az * math.sin(roll_rad)

        # Z ekseninde ayrıca yerçekimini çıkartıyorum çünkü sabit 9.81 m/s^2 var
        az_world = az * math.cos(pitch_rad) * math.cos(roll_rad) - 9.81

        # --- HIZ HESABI ---
        # Dünya koordinatlarındaki ivmeyi entegre ederek hızı elde ediyorum
        vx += ax_world * dt
        vy += ay_world * dt
        vz += az_world * dt

        # Sonuçları bastırıyorum
        print(f"Hız (m/s) -> X: {vx:.2f}, Y: {vy:.2f}, Z: {vz:.2f}")
        time.sleep(0.05)  # 50ms bekle (yaklaşık 20Hz örnekleme)

except KeyboardInterrupt:
    print("Ölçüm sonlandırıldı.")
