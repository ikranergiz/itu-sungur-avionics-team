import time

class PID:
    """
    Lightweight PID controller.
    Call the instance with the current measurement to obtain a control output.
    """
    def __init__(self, Kp, Ki, Kd, *,
                 setpoint=0.0,
                 sample_time=0.02,
                 output_limits=(None, None)):
        self.Kp, self.Ki, self.Kd = Kp, Ki, Kd
        self.setpoint            = setpoint
        self.sample_time         = sample_time   # seconds

        self._min, self._max     = output_limits
        self._integral           = 0.0
        self._prev_error         = 0.0
        self._prev_time          = time.perf_counter()

    # ------------------------------------------------------------------
    def __call__(self, measurement):
        """Compute PID output value for given measurement."""
        now   = time.perf_counter()
        dt    = now - self._prev_time
        if dt < self.sample_time:          # too early?
            return None                    # caller should ignore None
        self._prev_time = now

        # Error terms
        error   = self.setpoint - measurement
        d_error = (error - self._prev_error) / dt if dt > 0 else 0.0
        self._prev_error = error

        # Integral with anti-windup
        self._integral += error * dt
        if self._min is not None and self._integral * self.Ki < self._min:
            self._integral = self._min / self.Ki
        elif self._max is not None and self._integral * self.Ki > self._max:
            self._integral = self._max / self.Ki

        # PID formula
        output = (
            self.Kp * error +
            self.Ki * self._integral +
            self.Kd * d_error
        )

        # Output limiting
        if self._min is not None and output < self._min:
            output = self._min
        if self._max is not None and output > self._max:
            output = self._max

        return output

    # ------------------------------------------------------------------
    def reset(self):
        """Reset the controller internals (integral and derivative)."""
        self._integral = 0.0
        self._prev_error = 0.0
        self._prev_time  = time.perf_counter()

    def set_output_limits(self, lower=None, upper=None):
        """Dynamically adjust output range and clamp integral accordingly."""
        self._min, self._max = lower, upper
        # Re-clamp integral term
        if self.Ki != 0.0:
            if self._min is not None and self._integral * self.Ki < self._min:
                self._integral = self._min / self.Ki
            if self._max is not None and self._integral * self.Ki > self._max:
                self._integral = self._max / self.Ki
