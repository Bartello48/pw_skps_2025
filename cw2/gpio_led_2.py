
import gpio4
import time
import numpy as np

width = 0
max_value = 1
swap_point = 0
freq = 1250
target = 30
current_state = 0

gpio27 = gpio4.SysfsGPIO(27)
gpio27.export = True
gpio27.direction = 'low'
t0 = time.time()
t1 = time.time()
while t1-t0 < 10:
    current_width = np.sin((t1-t0)/20 * np.pi)
    if swap_point < t1-t0:
        current_state = 0 if current_state == 1 else 1
        if current_state == 0:
            zero_time = (1-current_width)/freq
            swap_point += zero_time
        else:
            swap_point += current_width/freq
    gpio27.value = current_state
    t1 = time.time()
gpio27.export = False
