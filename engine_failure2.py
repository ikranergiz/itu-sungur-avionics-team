import time
from pymavlink import mavutil
import math

class AdvancedDroneController:
    def __init__(self):
        self.master = None
        self.motor_failure_triggered = False
        self.failure_time = 0
        self.initial_position = None
        self.target_altitude = 40
        self.horizontal_trigger_distance = 5
        self.motor_channel = 2  # Motor #3 için
        self.pwm_fail_value = 900

    def connect(self):
        self.master = mavutil.mavlink_connection("127.0.0.1:14550")
        self.master.wait_heartbeat()
        print("Connected to vehicle")

    def set_flight_mode(self, mode):
        mode_id = self.master.mode_mapping()[mode]
        self.master.mav.set_mode_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
            mode_id
        )
        print(f"Flight mode changed to {mode}")

    def arm(self):
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
            0, 1, 0, 0, 0, 0, 0, 0
        )
        self.master.motors_armed_wait()
        print("Vehicle armed")

    def takeoff(self, altitude):
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
            0, 0, 0, 0, 0, 0, 0, altitude
        )
        print(f"Takeoff initiated to {altitude}m")

    def get_position(self):
        pos = self.master.recv_match(type='LOCAL_POSITION_NED', blocking=True)
        alt = self.master.recv_match(type='GLOBAL_POSITION_INT', blocking=True)
        vfr = self.master.recv_match(type='VFR_HUD', blocking=False)
        
        return {
            'x': pos.x, 'y': pos.y, 'z': -pos.z,
            'alt': alt.relative_alt / 1000.0,
            'vx': pos.vx, 'vy': pos.vy, 'vz': pos.vz,
            'ground_speed': vfr.groundspeed if vfr else 0,
            'airspeed': vfr.airspeed if vfr else 0
        }

    def trigger_motor_failure(self):
        print("\n!!! MOTOR FAILURE TRIGGERED !!!")
        
        # Servo PWM ile motoru kapat
        self.master.mav.command_long_send(
            self.master.target_system,
            self.master.target_component,
            mavutil.mavlink.MAV_CMD_DO_SET_SERVO,
            0, self.motor_channel, self.pwm_fail_value, 0, 0, 0, 0, 0
        )
        
        # Uçuş parametrelerini optimize et
        self.optimize_after_failure()
        
        self.motor_failure_triggered = True
        self.failure_time = time.time()
        self.initial_position = self.get_position()

    def optimize_after_failure(self):
        """Motor arızası sonrası PID ve hız ayarlarını optimize eder"""
        # Daha yumuşak kontrol için PID kazançlarını ayarla
        params = {
            'ATC_RAT_RLL_P': 0.12,  # Roll P gain
            'ATC_RAT_PIT_P': 0.12,  # Pitch P gain
            'WPNAV_SPEED': 600,     # Max horizontal speed (cm/s)
            'PSC_VELXY_P': 1.2      # Position controller velocity P gain
        }
        
        for name, value in params.items():
            self.master.mav.param_set_send(
                self.master.target_system,
                self.master.target_component,
                name.encode(),
                value,
                mavutil.mavlink.MAV_PARAM_TYPE_REAL32
            )

    def check_pid_performance(self, pos):
        """PID performansını detaylı kontrol eder"""
        if not self.motor_failure_triggered:
            return True
            
        current_time = time.time() - self.failure_time
        alt_error = abs(pos['alt'] - self.target_altitude)
        horiz_error = math.sqrt(pos['x']**2 + pos['y']**2) - self.horizontal_trigger_distance
        
        # Performans kriterleri
        stable_altitude = alt_error < 1.0  # 1m alt kaybı
        stable_horiz = abs(horiz_error) < 3.0  # 3m sapma
        
        if current_time < 20:  # İlk 20 saniye
            return stable_altitude and stable_horiz
        else:
            return stable_altitude  # Sonrasında sadece irtifa kontrolü

    def goto_position(self, x, y, z, timeout=120):
        """Konum kontrolü için geliştirilmiş fonksiyon"""
        start_time = time.time()
        last_print = 0
        
        while time.time() - start_time < timeout:
            current_time = time.time()
            pos = self.get_position()
            
            # Her 0.5 saniyede bir durum güncellemesi
            if current_time - last_print > 0.5:
                self.print_enhanced_status(pos)
                last_print = current_time
            
            # Motor arıza kontrolü
            if not self.motor_failure_triggered:
                distance = math.sqrt(pos['x']**2 + pos['y']**2)
                if distance > self.horizontal_trigger_distance:
                    self.trigger_motor_failure()
            
            # PID performans kontrolü
            pid_ok = self.check_pid_performance(pos)
            if self.motor_failure_triggered and not pid_ok:
                failure_duration = time.time() - self.failure_time
                if failure_duration > 60:  # 60 saniye sonra
                    print("\nPID stabilization failed! Initiating landing...")
                    self.set_flight_mode("LAND")
                    return False
            
            # Hedefe yakınlık kontrolü
            target_distance = math.sqrt((pos['x']-x)**2 + (pos['y']-y)**2)
            if target_distance < 2.0:  # 2m tolerans
                print("\nTarget position reached!")
                return True
            
            # Konum güncelleme
            self.master.mav.set_position_target_local_ned_send(
                0, self.master.target_system, self.master.target_component,
                mavutil.mavlink.MAV_FRAME_LOCAL_NED,
                0b110111111000,  # position control
                x, y, -z, 0, 0, 0, 0, 0, 0, 0, 0
            )
            
            time.sleep(0.1)
        
        print("\nTimeout reached! Initiating landing...")
        self.set_flight_mode("LAND")
        return False

    def print_enhanced_status(self, pos):
        """Gelişmiş durum raporu"""
        status = f"""
        {'-'*70}
        | {'PARAMETER':<15} | {'VALUE':<10} | {'UNIT':<8} | {'STATUS':<20} |
        {'-'*70}
        | {'Position X':<15} | {pos['x']:<10.2f} | {'m':<8} | {'':<20} |
        | {'Position Y':<15} | {pos['y']:<10.2f} | {'m':<8} | {'':<20} |
        | {'Altitude':<15} | {pos['alt']:<10.2f} | {'m':<8} | {'':<20} |"""
        
        if self.motor_failure_triggered:
            flight_time = time.time() - self.failure_time
            status += f"""
        | {'Motor Status':<15} | {'FAILED':<10} | {'':<8} | {'CH:{self.motor_channel}':<20} |
        | {'Failure Time':<15} | {flight_time:<10.1f} | {'s':<8} | {'':<20} |"""
            
            pid_status = "STABLE" if self.check_pid_performance(pos) else "UNSTABLE"
            status += f"""
        | {'PID Status':<15} | {pid_status:<10} | {'':<8} | {'':<20} |"""
        
        status += f"""
        {'-'*70}"""
        print(status)

    def land_and_disarm(self):
        """Güvenli iniş ve disarm işlemi"""
        print("\nStarting landing procedure...")
        self.set_flight_mode("LAND")
        
        while True:
            pos = self.get_position()
            self.print_enhanced_status(pos)
            
            if pos['alt'] < 0.5:
                print("\nLanding complete. Disarming...")
                self.master.mav.command_long_send(
                    self.master.target_system,
                    self.master.target_component,
                    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
                    0, 0, 0, 0, 0, 0, 0, 0
                )
                print("Vehicle disarmed")
                break
                
            time.sleep(1)

    def run_mission(self):
        try:
            # Başlangıç
            self.connect()
            self.set_flight_mode("GUIDED")
            self.arm()
            self.takeoff(self.target_altitude)
            
            # Kalkışı bekle
            while True:
                pos = self.get_position()
                self.print_enhanced_status(pos)
                if pos['alt'] >= self.target_altitude - 1.0:
                    break
                time.sleep(0.5)
            
            # Yatay uçuş (50m ileri)
            print("\nStarting horizontal flight to X:50m Y:0m")
            success = self.goto_position(50, 0, self.target_altitude)
            
            if success:
                print("\nMission completed successfully!")
            else:
                print("\nMission completed with safety landing")
            
            # İniş
            self.land_and_disarm()
            
        except Exception as e:
            print(f"\nError occurred: {str(e)}")
            self.land_and_disarm()

if __name__ == "__main__":
    controller = AdvancedDroneController()
    controller.run_mission()
