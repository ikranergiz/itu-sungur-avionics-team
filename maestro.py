import serial
import time

# Compact protocol (only have one maestro device)for Maestro servo controller
# https://www.pololu.com/docs/0J40/5.e

SET_TARGET_HEADER = 0x84  # Set Target command header
SET_ACCELERATION_HEADER = 0x89  # Set Acceleration command header
GET_ERROR_HEADER = 0xA1  # Get Error command header
GET_POSITION_HEADER = 0x90  # Get Position command header

MIN_TARGET = 800 * 4  # Minimum pulse width in microseconds 3200 
MAX_TARGET = 2200 * 4  # Maximum pulse width in microseconds 8832

MIN_ANGLE = 0  # Minimum angle in degrees
MAX_ANGLE = 135  # Maximum angle in degrees     

# "/dev/ttyAMA0" is hardware UART on Raspberry Pi 5 

class Maestro:
    
    def __init__(self,
                serial_dev="/dev/ttyAMA0",
                baud=9600,
                min_target=MIN_TARGET, max_target=MAX_TARGET,
                channels=(0, 2, 4, 5)):

        self.ser = serial.Serial(serial_dev, baud, timeout=1)
        self.min_target = min_target
        self.max_target = max_target
        self.max_angle = MAX_ANGLE
        self.min_angle = MIN_ANGLE
        self.baud = baud
        self.channels = channels

        # Set servo motors acceleration rate
        self.set_acceleration(0, 250)
        self.set_acceleration(2, 250)
        self.set_acceleration(4, 250)
        self.set_acceleration(5, 250)

        angle = int(135 / 2)
        # yaw
        self.set_angle(0, angle)
        self.set_angle(4, angle)

        # pitch
        angle = int(135 / 2)
        self.set_angle(2, angle)
        self.set_angle(5, angle)

    @staticmethod
    def _mask_target(target):
        lsb = target & 0x7F
        msb = (target >> 7) & 0x7F

        return lsb, msb
    
    @staticmethod
    def _validate_range(value, min_val, max_val, name="value"):
        if not (min_val <= value <= max_val):
            raise ValueError(f"{name} must be between {min_val} and {max_val}, got {value}.")
        else:
            return True

    def _is_channel_valid(self, channel):
        """Check if the channel is valid."""
        return channel in self.channels
    
    def set_angle(self, channel, angle):
        """
        Set the servo angle in degrees.
        The angle is converted to a target position in microseconds.
        """

        if not self._is_channel_valid(channel):
            raise ValueError(f"Invalid channel: {channel}. Valid channels are: {self.channels}")

        if not self._validate_range(angle, self.min_angle, self.max_angle, "angle"):
            raise ValueError(f"Angle must be between {self.min_angle} and {self.max_angle}, got {angle}.")

        target = self.angle_to_pwm(angle)
        self._set_target(channel, target)

    def angle_to_pwm(self, angle):
        pwm = int((angle / self.max_angle) * (self.max_target - self.min_target) + self.min_target)
        return pwm

    def _set_target(self, channel, target):
        """
        Set the servo target position in units of 0.25 microseconds.
        For example, for 1500us, pass 1500*4 = 6000.
        """
        # 0x84 (("Set Target")), <header> <channel>, <target LSB>, <target MSB>
        # target: 0-16383 maestro limit

        if not self._is_channel_valid(channel):
            raise ValueError(f"Invalid channel: {channel}. Valid channels are: {self.channels}")

        if not self._validate_range(target, self.min_target, self.max_target, "target"):
            raise ValueError(f"Target must be between {self.min_target} and {self.max_target}, got {target}.")

        # Convert target to LSB and MSB
        lsb, msb = self._mask_target(target)
        cmd = bytes([SET_TARGET_HEADER, channel, lsb, msb])
        self.ser.write(cmd)

    def set_acceleration(self, channel, accel):
        if not self._is_channel_valid(channel):
            raise ValueError(f"Invalid channel: {channel}. Valid channels are: {self.channels}")

        if not (0 <= accel <= 255):
            raise ValueError(f"Acceleration must be between 0 and 255, got {accel}.")

        # Convert target to LSB and MSB
        lsb, msb = self._mask_target(accel)
        cmd = bytes([SET_ACCELERATION_HEADER, channel, lsb, msb])
        self.ser.write(cmd)

    def get_position(self, channel):
        if not self._is_channel_valid(channel):
            raise ValueError(f"Invalid channel: {channel}. Valid channels are: {self.channels}")
        
        # Read the position from the Maestro controller
        self.ser.write(bytes([GET_POSITION_HEADER, channel]))
        time.sleep(0.1)  # Allow time for the response
        response = self.ser.read(2)  # Read 2 bytes for the position

        if len(response) != 2:
            raise IOError("Failed to read position from Maestro controller.")

        position = response[0] | (response[1] << 7)  # Combine LSB and MSB
        return position
    
    def get_error(self):
        # Read the error status from the Maestro controller
        self.ser.write(bytes([GET_ERROR_HEADER]))
        time.sleep(0.1)  # Allow time for the response
        response = self.ser.read(1)  # Read 1 byte for the error status

        if len(response) != 1:
            raise IOError("Failed to read error status from Maestro controller.")
            
        return response[0]

    def close(self):
        self.ser.close()