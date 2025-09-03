import time
import serial
import matplotlib.pyplot as plt
import matplotlib.animation as anim

plt.ion()
fig, ax = plt.subplots()
fig.patch.set_facecolor('#000000')
ax.set_facecolor('#000000')
ax.set_xlim(-1000, 1000)
ax.set_ylim(-1000, 1000)
dot, = ax.plot([], [], 'ro')

ax.tick_params(colors='white')
ax.xaxis.label.set_color('white')
ax.yaxis.label.set_color('white')

ser = serial.Serial('COM8', 115200, timeout=1)

sensor_1_x = 3
sensor_1_y = 4
sensor_2_x = 3
sensor_2_y = -4
sensor_3_x = -3
sensor_3_y = -4
sensor_4_x = -3
sensor_4_y = 4

while True:
    try:
        text = ser.readline().decode().strip()
        if text:
            print(f"Text: {text}")
            values = text.split(",")[1:]
            values[3].replace("\r\n", "")
            timestamp = text.split(",")[0]
            # print(f"Values: {values}")

            for i in range(len(values)):
                values[i] = int(values[i])

            x = [sensor_1_x * values[0] + sensor_2_x * values[1] + sensor_3_x * values[2] + sensor_4_x * values[3]]
            y = [sensor_1_y * values[0] + sensor_2_y * values[1] + sensor_3_y * values[2] + sensor_4_y * values[3]]

            dot.set_data(x, y)
            fig.canvas.draw()
            fig.canvas.flush_events()

            print(f"X: {x}")
            print(f"Y: {y}")
            
        
    except Exception as e:
        print(f"Error: {e}")