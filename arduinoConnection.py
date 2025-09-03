import serial

ser = serial.Serial('COM6', 115200, timeout=1)

while True:
    try:
        line = ser.readline().decode('utf-8').strip()
        if line:
            print(line)
    except:
        pass