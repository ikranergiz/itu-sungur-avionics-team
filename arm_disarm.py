# Import mavutil
from pymavlink import mavutil
import sys
# Create the connection
# Need to provide the serial port and baudrate(iletim hızı)
master = mavutil.mavlink_connection("127.0.0.1:14550")

"""
Restart the ArduSub board
master.reboot_autopilot()
"""

# Make sure the connection is valid
master.wait_heartbeat()

print("connected")

# Choose a mode
mode = 'GUIDED'

# Check if mode is available
if mode not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode))
    print('Try:', list(master.mode_mapping().keys()))
    sys.exit(1)

# Get mode ID
mode_id = master.mode_mapping()[mode]

# Set new mode
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)


# Arm
# master.arducopter_arm() or:
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    1, 0, 0, 0, 0, 0, 0)

# wait until arming confirmed (can manually check with master.motors_armed())
print("Waiting for the vehicle to arm")
master.motors_armed_wait()

print("Armed")

master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_NAV_TAKEOFF,
    0,
    0, 0, 0, 0, 0, 0, 10)


altitude = 0
while altitude <= 9.5:
    msg = master.recv_match()
    if not msg:
        continue
    if msg.get_type() == 'HEARTBEAT':
        msg = master.recv_match(type="GLOBAL_POSITION_INT",blocking=True)
        print(msg)
        altitude = msg.relative_alt/1000
        print(altitude)

print("The rise is over,switching to land mode")


# Choose a mode
mode1 = 'LAND'

# Check if mode is available
if mode1 not in master.mode_mapping():
    print('Unknown mode : {}'.format(mode1))
    print('Try:', list(master.mode_mapping().keys()))
    sys.exit(1)

# Get mode ID
mode_id = master.mode_mapping()[mode1]

# Set new mode
master.mav.set_mode_send(
    master.target_system,
    mavutil.mavlink.MAV_MODE_FLAG_CUSTOM_MODE_ENABLED,
    mode_id)


# Arm
# master.arducopter_arm() or:
master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    1, 0, 0, 0, 0, 0, 0)

print("Switched to land mode,landing is starting")


while altitude >= 0.5:
    msg = master.recv_match()
    if not msg:
        continue
    if msg.get_type() == 'HEARTBEAT':
        msg = master.recv_match(type="GLOBAL_POSITION_INT",blocking=True)
        print(msg)
        altitude = msg.relative_alt/1000
        print(altitude)

print("Landing was successful,disarm is taking place")

master.mav.command_long_send(
    master.target_system,
    master.target_component,
    mavutil.mavlink.MAV_CMD_COMPONENT_ARM_DISARM,
    0,
    0, 0, 0, 0, 0, 0, 0)
print("Disarm is over")
