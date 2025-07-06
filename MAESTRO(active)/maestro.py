import serial, time
import pigpio

class Maestro:
    CMD_SET_TARGET = 0x84        
    def __init__(self,
                 serial_dev="/dev/ttyAMA0",
                 baud=9600,
                 min_us=1000, max_us=2000,
                 channels=(0, 1, 2, 3)):
        self.ser        = serial.Serial(serial_dev, baud, timeout=1)
        self.min_us     = min_us
        self.max_us     = max_us
        self.channels   = channels        # flexible list
        self.pi         = pigpio.pi()     #can be used

    # ---------- auxilary ---------------------------------------------
    def _angle_to_target(self, angle):
        angle  = max(0, min(180, angle))
        us     = self.min_us + (angle / 180) * (self.max_us - self.min_us)#PWM
        return int(us * 4)  #Maestro unit

    def _write_target(self, ch, target):
        target = max(0, min(16383, target))
        lsb, msb = target & 0x7F, (target >> 7) & 0x7F
        self.ser.write(bytes([self.CMD_SET_TARGET, ch, lsb, msb]))

    # ---------- public--------------------------------------------
    def write_angle(self, ch, angle):
        self._write_target(ch, self._angle_to_target(angle))

    def write_angles(self, angles):
        if len(angles) != len(self.channels):
            raise ValueError("Angle list length must match channel list")
        for ch, ang in zip(self.channels, angles):
            self.write_angle(ch, ang)

    # ---------- YENİ: akıcı geçiş (ramp) -----------------------------
    def ramp(self, target_angles, duration=1.0, steps=50, easing=None):
        """
        target_angles : targets angle list
        duration      : total time
        steps         : steps=50 → 20ms frequency
        easing(t)     : opsiyonel 0-1 → 0-1 fonks (ör. sin, lambda t:t*t)
        """
        if len(target_angles) != len(self.channels):
            raise ValueError("Target list length must match channel list")

        # Basit başlangıç: ilk açıları 0 varsayıyoruz.
        start_angles = [0.0] * len(self.channels)

        for i in range(steps + 1):
            t = i / steps
            if easing:
                t = easing(t)
            current = [s + (e - s) * t
                       for s, e in zip(start_angles, target_angles)]
            self.write_angles(current)
            time.sleep(duration / steps)

    # ---------- set zero ---------------------------------------------
    def detach_all(self):
        for ch in self.channels:
            self._write_target(ch, 0)

    def close(self):
        self.detach_all()
        self.ser.close()
        self.pi.stop()
