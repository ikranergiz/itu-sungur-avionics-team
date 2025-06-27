import mpu9250

bus.write_byte_data(AK8963_address, 0x0A, 0x16)
# Manyetometreyi 16-bit çözünürlükte ve 100 Hz sürekli ölçüm modunda çalışacak şekilde ayarlama.
# 14-bit için address 0x06

if __name__ == "__main__":
  try:
    while True:
        #ivme verisi
        accel_xout = read_word_2c(0x3b)
        accel_yout = read_word_2c(0x3d)
        accel_zout = read_word_2c(0x3f)
        accel_xout_scaled = accel_xout / accel_gvalue(8)
        accel_yout_scaled = accel_yout / accel_gvalue(8)
        accel_zout_scaled = accel_zout / accel_gvalue(8)
    
        print("accelerometer x: %.2f g" % accel_xout_scaled)
        print("accelerometer y: %.2f g" % accel_yout_scaled)
        print("accelerometer z: %.2f g" % accel_zout_scaled)
    
        #jiroskop verisi
        gyro_xout = read_word_2c(MPU_address, 0x43)
        gyro_yout = read_word_2c(MPU_address, 0x45)
        gyro_zout = read_word_2c(MPU_address, 0x47)
        gyro_xout_scaled = gyro_xout / gyro_speedvalue(500)
        gyro_yout_scaled = gyro_yout / gyro_speedvalue(500)
        gyro_zout_scaled = gyro_zout / gyro_speedvalue(500)
    
        print("gyrometer x: %.2f g" % gyro_xout_scaled)
        print("gyrometer y: %.2f g" % gyro_yout_scaled)
        print("gyrometer z: %.2f g" % gyro_zout_scaled)
    
        # Manyetometre verisi
        mag_xout = read_word_2c(AK8963_address, 0x03)
        mag_yout = read_word_2c(AK8963_address, 0x05)
        mag_zout = read_word_2c(AK8963_address, 0x07)
    
        yaw = get_yaw(mag_xout, mag_yout)
        print("yaw: %.2f deg" % yaw)
        sleep(0.3)

  except Exception as e:
    print("Bir hata oluştu:", e)
      
