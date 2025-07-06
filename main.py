from datetime import time
import L298N

motor = L298N()

try:
    print("Program is starting...")
    motor.stop()
    time.sleep(90)
    for i in range(81):
        motor.forward(i)
        time.sleep(0.01)

    start_time = time.time()
    while time.time() - start_time < 30:
        motor.forward(80)
        time.sleep(0.01)

    for i in range(80,-1,-1):
        motor.forward(i)
        time.sleep(0.01)

    for i in range(81):
        motor.back(i)
        time.sleep(0.01)

    start_time = time.time()
    while time.time() - start_time < 30:
        motor.back(80)
        time.sleep(0.01)

    for i in range(81,-1,-1):
        motor.back(i)
        time.sleep(0.01)

    motor.stop()
    print("Program ended!")
    motor.shutdown()

except Exception as e:
    print(f"An error occurred: {e}")

