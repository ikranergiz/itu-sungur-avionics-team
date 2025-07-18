import numpy as np
class PID:
    def __init__(self, Kp, Ki, Kd, output_limits=(-float('inf'), float('inf'))):
        self.Kp = Kp
        self.Ki = Ki
        self.Kd = Kd

        self.integral = 0.0
        self.prev_error = 0.0
        self.output_min, self.output_max = output_limits

        self.clamping = 0

    def reset(self):
        self.integral = 0.0
        self.prev_error = 0.0

    def update(self, error, dt):
        P = self.Kp * error
        D = self.Kd * (error - self.prev_error) / dt if dt > 0 else 0.0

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
            clamp = 1

        self.prev_error = error
        return output_pid