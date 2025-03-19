## Zainstalwanie OpenWRT

Ze strony <a href = "https://downloads.openwrt.org/releases/23.05.3/targets/bcm27xx/bcm2711/openwrt-23.05.3-bcm27xx-bcm2711-rpi-4-ext4-factory.img.gz">OpenWRT</a> pobraliśmy system, a po uruchomieniu urządzenia loopback przepisaliśmy obraz systemu na 2 partycję dyskietki. Po utworzeniu potrzebnych katalogów przkopiowaliśmy potrzebne pliki i powiększyliśmy rozmiar dysku.

``` bash
cp /mnt/owrt/cmdline.txt /mnt/boot/user/
cp /mnt/owrt/kernel8.img /mnt/boot/user/
cp /mnt/owrt/bcm2711-rpi-4-b.dtb /mnt/boot/user/

resize2fs /dev/mmcblk0p2
```

Po restarcie masyzny uruchomił się sysytem OpenWRT.

## Konfiguracja sieciowa

W systemie OpenWRT zmieniliśmy kofiguracje sieci aby uzyskać łączność z komputerem. Używając edytora vi zmodyfikowaliśmy plik 
/etc/config/network
popraez zakomentowanie sekcji device oraz zmianę device sekcji interfejsu lan na eth0, oraz protokołu na dhcp. Po zalogowaniu się do systemu z poziomu przeglądarki zainstalowaliśmy potrzebne pakiety na raspberry pi.
- python3-smbus
- python3-pip
- gpiod-tools
- gpio4

## Obsługa gpio

Przetestowaliśmy obsługę diody na maszynie. Aby przygotować obsługę wykożysaliśmy następujące komendy:
``` bash
echo 27 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio27/direction

echo 1 > /sys/class/gpio/gpio27/value
echo 0 > /sys/class/gpio/gpio27/value
```

następnie rozwiązaliśmy cztery zadania:

### Rozwiązaina zadań 1-3

Rozwiązania tych zadań znajdują się w plikach źródłowych o odpowiednich nazwach.

- gpio_led_1.py
- gpio_led_2.py
- gpio_in.py


### program który będzie generował kolejne tony gamy c-dur w 2 oktawach

Schemat połączenia płytki:

![schemat połączenia płytki](image.png)

Rozwiązanie zadania przy użyciu PWM znajduje sie w pliku gpio_snd.py

