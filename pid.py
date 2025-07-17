class PID:
    def __init__(self, Kp, Ki, Kd):
        self.Kp = Kp  # Oransal kazanç
        self.Ki = Ki  # Integral kazanç
        self.Kd = Kd  # Türev kazanç

        self.prev_error = 0
        self.integral = 0

    def update(self, setpoint, measurement, dt):
        error = setpoint - measurement
        self.integral += error * dt
        print(dt)
        if dt < 0.1 :
            derivative = 0  # Türev bileşenini geçici olarak iptal et
        else:
            derivative = (error - self.prev_error) / dt

        output = (self.Kp * error) + (self.Ki * self.integral) + (self.Kd * derivative)

        self.prev_error = error
        return output
