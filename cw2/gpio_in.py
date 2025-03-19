import gpio4
import time

gpio27 = gpio4.SysfsGPIO(27)
gpio27.export = True
gpio27.direction = 'low'
gpio18 = gpio4.SysfsGPIO(18)
gpio18.export = True
gpio18.direction = 'in'
t0 = time.time()
while time.time() - t0 < 20:
    if gpio18.value == 0:
        gpio27.value = 1 if gpio27.value == 0 else 0
        while gpio18.value == 0:
            pass
gpio27.value = 0
gpio18.export = False
gpio27.export = False
