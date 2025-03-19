## Zainstalwanie OpenWRT

Ze strony <a href = "https://downloads.openwrt.org/releases/23.05.3/targets/bcm27xx/bcm2711/openwrt-23.05.3-bcm27xx-bcm2711-rpi-4-ext4-factory.img.gz">OpenWRT</a> pobraliśmy system. Korzystając z polecenia `losetup` utworzyliśmy urządzenie blokowe i załadowaliśmy na nie rozpakowany obraz systemu. Następnie, po uruchomieniu urządzenia loopback oraz zamontowaniu go w folderze `/mnt/owrt` przepisaliśmy obraz systemu na 2 partycje dyskietki. Po utworzeniu potrzebnych katalogów przkopiowaliśmy potrzebne pliki i powiększyliśmy rozmiar dysku.

``` bash
cp /mnt/owrt/cmdline.txt /mnt/boot/user/
cp /mnt/owrt/kernel8.img /mnt/boot/user/
cp /mnt/owrt/bcm2711-rpi-4-b.dtb /mnt/boot/user/

resize2fs /dev/mmcblk0p2
```

Po restarcie masyzny uruchomił się sysytem OpenWRT.

## Konfiguracja sieciowa

W systemie OpenWRT zmieniliśmy kofiguracje sieci aby uzyskać łączność z internetem. Używając edytora vi zmodyfikowaliśmy plik `/etc/config/network` poprzez zakomentowanie wymaganych fragmentów sekcji `device` oraz zmianę interfejsu lan na eth0, oraz protokołu na dhcp. Po zrestartowaniu sieci sprawdziliśmy adres IP naszego RPI4 i przetestowaliśmy połączenie logując się do interfejsu HTTP na komputerze. 

## Instalacja pakietów
W celu aktualizacjy listy pakietów wykorzystaliśmy polecenie `opkg update`, a następnie zainstalowaliśmy pakiety potrzebne do realizacji ćwiczenia przy pomocy `opkg install`. Lista tych pakietów znajduję się poniżej:

- python3-smbus
- python3-pip
- gpiod-tools

Następnie przy użyciu polecenia `pip` pobraliśmy moduł `gpio4` do pythona.

## Obsługa gpio przy pomocy sysfs

Przetestowaliśmy obsługę diody na maszynie. Aby przygotować obsługę wykorzystaliśmy następujące komendy:
``` bash
echo 27 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio27/direction

echo 1 > /sys/class/gpio/gpio27/value
echo 0 > /sys/class/gpio/gpio27/value
```

Powyższe komendy zapisaliśmy także jako skrypt shellowy w pliku `dioda.bash`

### Rozwiązaina zadań 1-3

Rozwiązania tych zadań znajdują się w plikach źródłowych o odpowiednich nazwach.

- gpio_led_1.py
- gpio_led_2.py
- gpio_in.py


### Program który będzie generował kolejne tony gamy c-dur w 2 oktawach

Schemat połączenia komponentów:

![schemat połączenia płytki](image.png)

Rozwiązanie zadania przy użyciu PWM znajduje sie w pliku `gpio_snd.py`

