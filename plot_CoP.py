import matplotlib.pyplot as plt

plt.ion()
fig, ax = plt.subplots()
fig.patch.set_facecolor('#000000')
ax.set_facecolor('#000000')
ax.set_xlim(0, 20)
ax.set_ylim(0, 15)
dot, = ax.plot([], [], 'ro')

ax.tick_params(colors='white')
ax.xaxis.label.set_color('white')
ax.yaxis.label.set_color('white')

while True:
    x=[float(input("X: "))]
    y=[float(input("Y: "))]
    dot.set_data(x, y)
    fig.canvas.draw()
    fig.canvas.flush_events()