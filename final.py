# Importing Required Modules
import serial

ser = serial.Serial('COM8', 115200, timeout=1)
text = ""

values = [0, 0, 0, 0]
tare_sums = [0, 0, 0, 0]
tare_counts = [0, 0, 0, 0]
tare_offets = [0, 0, 0, 0]

tared = False
calibrated = False

while True:
    try:
        line = ser.read().decode()
        if line:
            if line != "\n":
                text += line
            else:
                t = text
                text = ""
                values = list(t.split(","))
                print(values[:4])

                if not tared:
                    if int(t[7]) >= 0 and int(t[7]) <= 3:
                        tare_sums[int(t[7])] += int(t[9:])
                        tare_counts[int(t[7])] += 1
                    
                    if tare_counts[0] >= CALIBRATION_AMOUNT and tare_counts[1] >= CALIBRATION_AMOUNT and tare_counts[2] >= CALIBRATION_AMOUNT and tare_counts[3] >= CALIBRATION_AMOUNT:
                        for i in range(4):
                            tare_offsets[i] = sums[i] // counts[i]
                        tared = True
                        print(tare_offsets)
                    
                    print(counts)
    except ValueError:
        pass