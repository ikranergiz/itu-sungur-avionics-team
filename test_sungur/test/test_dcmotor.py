# tests/test_dcmotor.py   --->  senaryoda test dosyasının yeri

import types, sys, importlib, pathlib

# -------------------------------------------------
# 1) FAKE GPIOZERO
# -------------------------------------------------
class DummyDigital:
    def __init__(self, pin):
        self.pin = pin
        self.active = False

    def on(self):  self.active = True
    def off(self): self.active = False

    @property
    def value(self):
        return 1 if self.active else 0


class DummyPWM(DummyDigital):
    def __init__(self, pin):
        super().__init__(pin)
        self._speed = 0.0

    @property
    def value(self):
        return self._speed

    @value.setter
    def value(self, val):
        self._speed = max(0.0, min(1.0, float(val)))

    def off(self):
        self._speed = 0.0
        super().off()


# gpiozero'yu sahteleyip enjekte et
fake_gpiozero = types.ModuleType("gpiozero")
fake_gpiozero.DigitalOutputDevice = DummyDigital
fake_gpiozero.PWMOutputDevice     = DummyPWM
sys.modules["gpiozero"] = fake_gpiozero

# -------------------------------------------------
# 2) PROJE KÖKÜNÜ sys.path'e EKLE
# -------------------------------------------------
#  tests/   ->  parent      (index 0)
#  project/ ->  parents[1]  (index 1)  <-- asıl kök
project_root = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(project_root))      # en öne eklemek güvenli

# Artık source.dcmotor normal paket gibi import edilebilir
motor_mod = importlib.import_module("source.dcmotor")

# -------------------------------------------------
# 3) TESTLER
# -------------------------------------------------
def test_init_off_state():
    m = motor_mod.DCMotor(1, 2, 3)
    assert m.in1.value == 0
    assert m.in2.value == 0
    assert m.ena.value == 0.0

def test_forward():
    m = motor_mod.DCMotor(4, 5, 6)
    m.forward(0.8)
    assert m.in1.value == 1
    assert m.in2.value == 0
    assert m.ena.value == 0.8

def test_backward():
    m = motor_mod.DCMotor(7, 8, 9)
    m.backward(0.3)
    assert m.in1.value == 0
    assert m.in2.value == 1
    assert m.ena.value == 0.3

def test_stop():
    m = motor_mod.DCMotor(10, 11, 12)
    m.forward(0.5)
    m.stop()
    assert m.in1.value == 0
    assert m.in2.value == 0
    assert m.ena.value == 0.0
