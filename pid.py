import numpy as np
class PID:
    def __init__(self, Kp, Ki, Kd, output_limits=(-float('inf'), float('inf'))):
        self.Kp = Kp
        self.Ki = Ki
        self.Kd = Kd

        self.integral = 0.0
        self.prev_error = None
        self.output_min, self.output_max = output_limits

        self.clamping = 0

    def reset(self):
        self.integral = 0.0
        self.prev_error = 0.0

    def update(self, error, servo_angle, dt):
        P = self.Kp * error

        if self.prev_error is None:
            D = 0.0
         
        else:
            D = self.Kd * (error - self.prev_error) / dt

        # Tentative integral update
        if not self.clamping:
            new_integral = self.integral + error * dt
            I = self.Ki * new_integral
        else:
            I = 0

        output_pid = P + I + D

        # Clamp output
        if output_pid < self.output_min:
            output_clamping = self.output_min
        elif output_pid > self.output_max:
            output_clamping = self.output_max
        else:
            output_clamping = output_pid

        if output_pid == output_clamping:
            saturation1 = 0
        else:
            saturation1 = 1

        if np.sign(output_pid) == np.sign(error):
            saturation2 = 1
        else:
            saturation2 = -1

        if saturation1 and saturation2 == 1:
            self.clamping = 1
        else:
            self.clamping = 0

        if self.clamping and error > 0:
            output_clamping = int(135/2)
            self.integral = 0

        self.prev_error = error

        return output_clamping