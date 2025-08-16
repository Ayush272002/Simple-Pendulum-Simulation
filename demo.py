import pendulum
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import numpy as np

# Parameters
theta0 = 0.5       # initial angle (rad)
length = 1.0       # pendulum length (m)
mass = 1.0         # mass (kg)
damping = 0.2      # damping coefficient (kg·m²/s)
dt = 0.02          # time step

pend = pendulum.Pendulum(theta0, length, mass, damping)

frames = []
thetas = []

threshold = 0.01  
max_steps = 20000 
for step in range(max_steps):
    pend.step(dt)
    theta = pend.get_theta()
    thetas.append(theta)
    frames.append(step)

    if abs(theta) < threshold and abs(thetas[-1] - thetas[-2]) / dt < threshold and step > 10:
        break

fig, ax = plt.subplots()
ax.set_xlim(-1.2 * length, 1.2 * length)
ax.set_ylim(-1.2 * length, 0.2 * length)
ax.set_aspect('equal')
ax.grid(True)

line, = ax.plot([], [], 'o-', lw=3)

def update(frame_idx):
    theta = thetas[frame_idx]
    x = length * np.sin(theta)
    y = -length * np.cos(theta)
    line.set_data([0, x], [0, y])
    return line,

ani = animation.FuncAnimation(fig, update, frames=len(thetas), interval=dt*1000, blit=True)
ani.save("pendulum.mp4", writer="ffmpeg", fps=30)

print(f"Animation saved as pendulum.mp4 ({len(thetas)} frames)")
