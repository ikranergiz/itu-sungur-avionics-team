from rpi_hardware_pwm import HardwarePWM
import time, signal, sys

PIN_CH = 2  # GPIO18 ? PWM kanal2 (GPIO12?0, 13?1, 18?2, 19?3)
PWM_HZ = 50  # 20ms period (ESC/servo standardi)
MIN_US = 1150  # tam kapali gaz
ARM_US = 1506  # ntr (thrusterlarda genelde)
MAX_US = 1700  # tam gaz
RAMP_STEP = 5  # s artis
RAMP_DLY = 0.2  # s

pwm = HardwarePWM(pwm_channel=PIN_CH, hz=PWM_HZ)
pwm.start(0)  # duty %0


def set_us(pw):
    """s ? duty % evirip gnder"""
    duty = pw / 20000 * 100  # 2000s = 100%
    pwm.change_duty_cycle(duty)


def clean(*_):
    set_us(0)  # sinyal kes
    pwm.stop()
    print("\n??  PWM durduruldu, ikiliyor.")
    sys.exit(0)


signal.signal(signal.SIGINT, clean)

# --- Test senaryosu ---
print("? 1000s gnderiliyor (ESC'ye sinyal grnsn).")
set_us(MIN_US)

print("  Simdi bataryayi tak, 3 uzun + 2 kisa bip'i dinle...")
time.sleep(1)  # ESC arm sresi

print("? Ramp basliyor (1100-1900s).")
for us in range(1500, MAX_US + 1, RAMP_STEP):
    set_us(us)
    time.sleep(RAMP_DLY)

time.sleep(15)

for us in range(MAX_US + 1, 1506, (RAMP_STEP) * (-1)):
    set_us(us)
    time.sleep(RAMP_DLY)
# RAMP_DLY -= 0.02

print("? 10sn tam gaz.")
time.sleep(10)

clean()
