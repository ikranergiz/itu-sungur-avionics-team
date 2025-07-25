import time
import math

class PIDController:
    def __init__(self, kp, ki, kd, max_output=100.0, max_integral=50.0):
        self.kp = kp
        self.ki = ki
        self.kd = kd
        self.max_output = max_output
        self.min_output = -max_output
        self.max_integral = max_integral
        
        self.previous_error = 0.0
        self.integral = 0.0
        self.previous_time = time.time()
        
    def calculate(self, error):
        current_time = time.time()
        dt = current_time - self.previous_time
            
        # Proportional term
        proportional = self.kp * error
        
        # Integral term (anti-windup)
        self.integral += error * dt
        self.integral = max(min(self.integral, self.max_integral), -self.max_integral)
        integral = self.ki * self.integral
        
        # Derivative term
        derivative = self.kd * (error - self.previous_error) / dt
        
        # Total output
        output = proportional + integral + derivative
        output = max(min(output, self.max_output), self.min_output)
        
        self.previous_error = error
        self.previous_time = current_time
        
        return output
    
    def reset(self):
        self.integral = 0.0
        self.previous_error = 0.0
        self.previous_time = time.time()

class EmergencyController:
    """Emergency controller - Ultra aggressive"""
    def __init__(self):
        self.pid = PIDController(kp=25.0, ki=15.0, kd=8.0, max_output=100.0)
        self.emergency_threshold = 2.0  # For errors above 2m, emergency mode
        
    def is_emergency(self, error):
        return abs(error) > self.emergency_threshold
    
    def calculate(self, error):
        if self.is_emergency(error):
            # In emergency, apply maximum force
            return 100.0 if error > 0 else -100.0
        else:
            return self.pid.calculate(error)

class PrecisionController:
    """Controller for precise adjustments"""
    def __init__(self):
        self.pid = PIDController(kp=8.0, ki=3.0, kd=2.0, max_output=30.0)
        self.precision_threshold = 0.2  # For errors below 20cm, use precision mode
        
    def is_precision_needed(self, error):
        return abs(error) <= self.precision_threshold
    
    def calculate(self, error):
        return self.pid.calculate(error)

class StabilizationController:
    """Controller for stabilization"""
    def __init__(self):
        self.pid = PIDController(kp=12.0, ki=6.0, kd=4.0, max_output=60.0)
        self.oscillation_detector = OscillationDetector()
        
    def calculate(self, error, depth_history):
        # Oscillation check
        if self.oscillation_detector.detect_oscillation(depth_history):
            # If oscillation is detected, apply smoother control
            return self.pid.calculate(error) * 0.7
        else:
            return self.pid.calculate(error)
class OscillationDetector:
    """oscillation detection"""
    def __init__(self, window_size=10):
        self.window_size = window_size
        self.oscillation_threshold = 3  # Minimum salınım sayısı
        
    def detect_oscillation(self, depth_history):
        if len(depth_history) < self.window_size:
            return False
            
        recent_data = depth_history[-self.window_size:]
        
        # Yön değişikliklerini say
        direction_changes = 0
        for i in range(1, len(recent_data)-1):
            if ((recent_data[i] > recent_data[i-1]) and (recent_data[i] > recent_data[i+1])) or \
               ((recent_data[i] < recent_data[i-1]) and (recent_data[i] < recent_data[i+1])):
                direction_changes += 1

class AggressiveDepthController:
    """Main controller - Contains different sub-controllers"""
    
    def __init__(self):
        # lower-level controllers
        self.emergency_controller = EmergencyController()
        self.precision_controller = PrecisionController()
        self.stabilization_controller = StabilizationController()
        
        # Main parameters
        self.target_depth = 0.0
        self.dead_zone = 0.03  # 3 cm dead zone
        
        # State tracking
        self.depth_history = []
        self.max_history = 20
        self.current_mode = "NORMAL"
        
        # Performance metrics
        self.control_start_time = time.time()
        self.successful_holds = 0
        
    def set_target_depth(self, target_depth):
        self.target_depth = target_depth
        self.reset_all_controllers()
        
    def reset_all_controllers(self):
        self.emergency_controller.pid.reset()
        self.precision_controller.pid.reset()
        self.stabilization_controller.pid.reset()
        self.depth_history.clear()
        self.current_mode = "NORMAL"
        
    def update_depth_history(self, current_depth):
        self.depth_history.append(current_depth)
        if len(self.depth_history) > self.max_history:
            self.depth_history.pop(0)
    
    def determine_control_mode(self, error):
        if self.emergency_controller.is_emergency(error):
            return "EMERGENCY"
        elif self.precision_controller.is_precision_needed(error):
            return "PRECISION"
        else:
            return "STABILIZATION"
    
    def calculate_control_output(self, current_depth):
        error = self.target_depth - current_depth
        self.update_depth_history(current_depth)
        
        # Control hold zone
        if abs(error) < self.dead_zone:
            self.current_mode = "HOLD"
            self.successful_holds += 1
            return 0.0
        
        control_mode = self.determine_control_mode(error)
        self.current_mode = control_mode
        
        if control_mode == "EMERGENCY":
            control_output = self.emergency_controller.calculate(error)
        elif control_mode == "PRECISION":
            control_output = self.precision_controller.calculate(error)
        else:  # STABILIZATION
            control_output = self.stabilization_controller.calculate(error, self.depth_history)
        
        return control_output
    
    def get_motor_commands(self, current_depth):
        control_output = self.calculate_control_output(current_depth)
        error = self.target_depth - current_depth
        
        if control_output > 0:
            direction = "DOWN"
            thrust = min(int(control_output), 100)
        elif control_output < 0:
            direction = "UP" 
            thrust = min(int(abs(control_output)), 100)
        else:
            direction = "HOLD"
            thrust = 0
        
        # Adaptive thrust adjustment - for fast changes
        if len(self.depth_history) >= 2:
            depth_change_rate = abs(self.depth_history[-1] - self.depth_history[-2])
            if depth_change_rate > 0.1:  # Rapid change
                thrust = min(thrust + 20, 100)  # Increase thrust
    
    def get_depth_change_rate(self):
        if len(self.depth_history) < 2:
            return 0.0
        return round(abs(self.depth_history[-1] - self.depth_history[-2]), 4)
    
    def is_at_target(self, current_depth, tolerance=0.1):
        error = abs(self.target_depth - current_depth)
        return error <= tolerance
    
    def force_emergency_mode(self):
        self.current_mode = "EMERGENCY"
        
    def optimize_parameters(self, performance_data):
        if performance_data.get('oscillation_frequency', 0) > 0.3:
            # Too much oscillation, use softer parameters
            self.stabilization_controller.pid.kd *= 0.8
            self.precision_controller.pid.kp *= 0.9
        elif performance_data.get('response_time', 0) > 5.0:
            # Too slow response, use more aggressive parameters
            self.emergency_controller.pid.kp *= 1.1
            self.stabilization_controller.pid.ki *= 1.1
