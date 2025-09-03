import serial
import matplotlib.pyplot as plt
import matplotlib.animation as animation

ser = serial.Serial('COM8', 115200, timeout=1)

fig, ax = plt.subplots()
bars = ax.bar(['Top Right', 'Bottom Right', 'Bottom Left', 'Top Left'], [0, 0, 0, 0])
ax.set_ylim(-10000000, 10000000)

values = [0, 0, 0, 0]

def update(frame):
    line = ser.readline().decode().strip()
    print(line)
    try:
        line = line.split(",")[:4]
        for index, value in enumerate(line):
            values[index] = int(value)
        if len(values) == 4:
            for bar, val in zip(bars, values):
                try:
                    bar.set_height(val)
                except:
                    pass
                
        print(len(values))
    except Exception as e:
        print(f"Error: {e}")

anim = animation.FuncAnimation(fig, update, interval=1)
plt.title("Values")
plt.tight_layout()
plt.show()

ser.close()