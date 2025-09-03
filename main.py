import time
import serial
import matplotlib.pyplot as plt
import matplotlib.animation as animation

ser = serial.Serial('COM8', 115200, timeout=1)

values = [0, 0, 0, 0]
sums = [0, 0, 0,0]
counts = [0, 0, 0, 0]
tare_offsets = [0, 0, 0, 0]
maxes = [-1000000000, -1000000000, -1000000000, -1000000000]
mins = [1000000000, 1000000000, 1000000000, 1000000000]
map_counts = [0, 0, 0, 0]
calibration_counts = [0, 0, 0, 0]
calibration_extremes = [1000000000, 1000000000, 1000000000, 0]
calibrated = [False, False, False, False]

text = ""
out = []

mapped = False
tared = False
calibrated = False

target_num = 0

fig, ax = plt.subplots()
bars = ax.bar(['Sensor 0', 'Sensor 1', 'Sensor 2', 'Sensor 3'], [0, 0, 0, 0])

CALIBRATION_AMOUNT = 100

time.sleep(10)

while True:
    try:
        line = ser.read().decode('utf-8')
        if line:
            if line != "\n":
                text += line
            else:
                if not tared:
                    t = text
                    text = ""
                    if int(t[7]) >= 0 and int(t[7]) <= 3:
                        sums[int(t[7])] += int(t[9:])
                        counts[int(t[7])] += 1
                    
                    if counts[0] >= CALIBRATION_AMOUNT and counts[1] >= CALIBRATION_AMOUNT and counts[2] >= CALIBRATION_AMOUNT and counts[3] >= CALIBRATION_AMOUNT:
                        for i in range(4):
                            tare_offsets[i] = sums[i] // counts[i]
                        tared = True
                        print(tare_offsets)
                    
                    print(counts)
                
                elif not mapped:
                    t = text
                    text = ""
                    num = int(t[7])
                    if num >= 0 and num <= 3:
                        val = int(t[9:]) - tare_offsets[int(t[7])]
                        if val > maxes[num]:
                            maxes[num] = val
                        if val < mins[num]:
                            mins[num] = val
                        map_counts[num] += 1
                    
                    if map_counts[0] >= CALIBRATION_AMOUNT and map_counts[1] >= CALIBRATION_AMOUNT and map_counts[2] >= CALIBRATION_AMOUNT and map_counts[3] >= CALIBRATION_AMOUNT:
                        mapped = True
                        print(maxes)
                        print(mins)
                        print("Now place a known weight on sensor 1")
                        time.sleep(10)
                    
                    print(map_counts)
                
                elif not calibrated:
                    t = text
                    text = ""
                    num = int(t[7])
                    if not calibrated[num]:
                        if num == target_num:
                            if num >= 0 and num <= 3:
                                val = int(t[9:]) - tare_offsets[int(t[7])]
                                if num < 3:
                                    if val < calibration_extremes[num]:
                                        calibration_extremes[num] = val
                                elif num == 3:
                                    if val > calibration_extremes[num]:
                                        calibration_extremes[num] = val
                                calibration_counts[num] += 1
                            
                            if calibration_counts[target_num] >= CALIBRATION_AMOUNT:
                                calibrated = True
                                print(calibration_extremes)
                                target_num += 1
                                if target_num == 4:
                                    calibrated = True
                                print("Now place a known weight on the next sensor")
                                time.sleep(10)
                    
                    print(calibration_counts)

                    if calibrated:
                        print("Calibration Extremes: " + str(calibration_extremes))
                else:
                    t = text
                    text = ""
                    num = int(t[7])
                    if int(t[7]) >= 0 and int(t[7]) <= 3:
                        print(f"Sensor {num}: {float(t[9:]) / calibration_extremes[num]}")
                    
    except Exception as e:
        pass