
import gpio4
import time
import numpy as np

pwm = gpio4.SysfsPWM(27)
pwm.frequency = 1250
pwm.percantage = 0
pwm.polarity = "inversed"
pwm.enable = True
t0 = time.time()
t_start = t0
t1 = t0
while t1 - t0 < 10:
    pwm.percantage = int(100*np.sin((t1-t0)/20 * np.pi))