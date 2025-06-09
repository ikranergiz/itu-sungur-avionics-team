import serial


class MaestroUART(object):
    def __init__(self, device='/dev/serial0', baudrate=9600):
        # Raspberry Pi 5 için uygun port ve baudrate

        self.ser = serial.Serial(device)
        self.ser.baudrate = baudrate
        self.ser.bytesize = serial.EIGHTBITS
        self.ser.parity = serial.PARITY_NONE
        self.ser.stopbits = serial.STOPBITS_ONE
        self.ser.xonxoff = False
        self.ser.timeout = 0  # Eğer veri yoksa beklemez, hemen boş değer döner.

    def get_error(self):
        command = bytes([0xAA, 0x0C, 0xA1 & 0x7F])  # Komut oluşturuluyor
        self.ser.write(command)  # Komut Maestro’ya gönderiliyor
        data = [b'\x00', b'\x00']  # Gelen iki byte veriyi tutacak liste
        n = 0
        while n != 2:
            data[n] = self.ser.read(1)  # 1 byte oku
            if not data[n]:
                continue  # veri gelmediyse tekrar dene
            n = n + 1  # veri geldiyse bir sonrakine geç
        return (int.from_bytes(data[0], byteorder='big') & 0x7F) + ((int.from_bytes(data[1], byteorder='big') & 0x7F) << 7)

    def get_position(self, channel): #kanal numarasını almalı 0-5 arası bir değer
        command = bytes([0xAA, 0x0C, 0x90 & 0x7F, channel])
        self.ser.write(command)
        data = [b'\x00', b'\x00']
        n = 0
        while n != 2:
            data[n] = self.ser.read(1)
            if not data[n]: continue
            n = n + 1
        return int.from_bytes(data[0], byteorder='big') + 256 * int.from_bytes(data[1], byteorder='big')

    def set_speed(self, channel, speed):
        command = bytes([0xAA, 0x0C, 0x87 & 0x7F, channel, speed & 0x7F, (speed >> 7) & 0x7F])
        # 0xAA Başlangıç baytı
        # Micro Maestro için 12 yani 0x0C
        # 'Set Speed' komutu (0x87), & 0x7F → güvenlik için sadece 7 bit alınır
        # speed & 0x7F Speed değerinin alt 7 biti (LSB)
        # (speed >> 7) & 0x7F Speed değerinin üst 7 biti (MSB)
        self.ser.write(command)

    def set_acceleration(self, channel, accel):
        # accel: Hızlanma değeri, 0 ile 255 arasında.
        # 0 ise hızlanma sınırı yok, yani servo istediği hızda aniden hareket edebilir.

        command = bytes([0xAA, 0x0C, 0x89 & 0x7F, channel, accel & 0x7F, (accel >> 7) & 0x7F])
        self.ser.write(command)

    def set_target(self, channel, target):
        # Kanalın hedef pozisyonunu çeyrek mikrosaniye cinsinden ayarlar (target = 4 x mikro saniye)
        command = bytes([0xAA, 0x0C, 0x84 & 0x7F, channel, target & 0x7F, (target >> 7) & 0x7F])
        self.ser.write(command)

    def close(self):
        # seri portları kapatır
        self.ser.close();


if __name__ == '__main__':
    # min_pos ve max_pos, servoların alabileceği minimum ve maksimum pozisyon değerleridir.
    # burda çeyrek mikro saniye cinsinden değerlei *4 yapılır
    # 4000 - 8000 μs
    min_pos = 1000 * 4
    max_pos = 2000 * 4

    maestro_control = MaestroUART('/dev/serial0', 9600)
    channels = [0, 1, 2, 3]


    for channel in channels:
        error = maestro_control.get_error()
        if error:
            print(error)

        accel = 5
        maestro_control.set_acceleration(channel, accel)

        speed = 32
        maestro_control.set_speed(channel, speed)

        position = maestro_control.get_position(channel)
        print('Position is: %d quarter-microseconds' % position)

        if position < min_pos + ((max_pos - min_pos) / 2):  # if less than halfway
            target = max_pos
        else:
            target = min_pos

        print('Moving to: %d quarter-microseconds' % target)
        maestro_control.set_target(channel, target)

    maestro_control.close()
