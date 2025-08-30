def sign(x):
    if x > 0:
        return 1
    elif x < 0:
        return -1
    else:
        return 0

THRESHOLD = 0.7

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

    def update(self, error, dt, threshold):
        P = self.Kp * error

        if self.prev_error is None:
            D = 0.0
         
        else:
            D = self.Kd * (error - self.prev_error) / dt
            #D, zi_d = lp_step(D, zi_d, sos)

        if (threshold > THRESHOLD) and (not self.clamping):
            new_integral = self.integral + error * dt
            I = self.Ki * new_integral

        else:
            I = 0

        output_pid = P + I + D
        #print(f"P:{P:.2f} I:{I:.2f} D:{D:.2f}, {self.clamping}")

        # Clamp output
        if output_pid <= self.output_min:
            output_clamping = self.output_min
        elif output_pid >= self.output_max:
            output_clamping = self.output_max
        else:
            output_clamping = output_pid

        if (output_pid == output_clamping) and (sign(output_pid) == sign(error)):
            self.clamping = 1
        else:
            self.clamping = 0

        if self.clamping and error > 0:
            output_clamping = 0
            self.prev_error = 0
            self.integral = 0

        self.prev_error = error
        return output_clamping