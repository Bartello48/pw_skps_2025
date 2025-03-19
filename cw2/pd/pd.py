import matplotlib.pyplot as plt
import numpy as np

width = 0.4
max_value = 2
time = np.linspace(0, 10, 1000, False)
swap_point = 0
start_freq = 3
current_freq = start_freq
target = 30
current_state = 0
values = []

for val in time:
    current_freq = np.interp(val, [0, 5, 10], [start_freq, target, start_freq])
    if swap_point < val:
        current_state = np.abs(current_state - max_value)
        if current_state == 0:
            zero_time = (1-width)/current_freq
            swap_point += zero_time
        else:
            swap_point += width/current_freq

    values.append(current_state)

plt.figure(figsize=(12, 4), dpi=200)
plt.plot(time, values, linewidth=0.3)
plt.title("Changing frequency")
plt.ylabel("Value")
plt.xlabel("Time")
plt.savefig("changing_frequency.png")
plt.show(block=True)

freq = 2
current_state = 0
time = np.linspace(0, 10, 1000, False)
values = []
current_width = 0.1
swap_point = 0

for val in time:
    current_width = np.interp(val, [0, 5, 10], [0.1, 0.9, 0.1])
    if swap_point < val:
        current_state = np.abs(current_state - max_value)
        if current_state == 0:
            zero_time = (1-current_width)/freq
            swap_point += zero_time
        else:
            swap_point += current_width/freq

    values.append(current_state)

plt.plot(time, values)
plt.title("Changing width")
plt.ylabel("Value")
plt.xlabel("Time")
plt.savefig("changing_duty.png")
plt.show(block=True)