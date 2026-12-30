import serial
import time

arduino = serial.Serial('/dev/ttyUSB0', 9600, timeout=2)

# Arduino resets when connection opens
time.sleep(2)

# Clear any old data
arduino.reset_input_buffer()

# Send message
arduino.write(b"test\n")

# Wait for response
response = arduino.readline().decode('utf-8').strip()

if response:
    print("Arduino responded:", response)
else:
    print("No response from Arduino!")

arduino.close()
