import gpio4
import time

freqs = [261, 293, 329, 349, 391, 440, 493, 523, 587, 659, 698, 783, 880, 987]

width = 0.5
swap_point = 0
current_state = 0

gpio20 = gpio4.SysfsGPIO(20)
gpio20.export = True
gpio20.direction = "low"

for freq in freqs:
    t0 = time.time()
    t1 = time.time()
    while t1-t0 < 1:

        if swap_point < t1-t0:
            current_state = 1 if current_state == 0 else 0
            if current_state == 0:
                zero_time = (1-width)/freq
                swap_point += zero_time
            else:
                swap_point += width/freq
        gpio20.value = current_state
        t1 = time.time()
    current_state = 0
    gpio20.value = current_state
    swap_point = 0
gpio20.export = False
