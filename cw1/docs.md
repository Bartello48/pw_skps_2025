# Ćwiczenie laboratoryjne 1
## Bartosz Bróździński 331363, Kajetan Witkowski 331452

# Zbudowanie systemu z ramdyskiem
W celu zbudowaniu systemu z ramdyskiem poleceniem <mark style="background-color: #87fffd">make raspberrypi4_64_defconfig</mark> wybralismy podstawową konfigurację. Następnie poleceniem <mark style="background-color: #87fffd">make menuconfig</mark> włączyliśmy menu konfiguracyjne i dokonalismy następujących zmian:
- toolchain ustawiliśmy na external
- wyłączyliśmy dysk w formacie ext4
- włączyliśmy initial RAM filesystem
- ustawiliśmy kompresję na gzip

Pełna konfiguracja systemu znajduje sie w pliku .config_initramfs

# Zbudowanie systemu z systemem plików ext2

W celu zbudowaniu systemu z systemme plików ext2 poleceniem <mark style="background-color: #87fffd">make raspberrypi4_64_defconfig</mark> wybralismy podstawową konfigurację. Następnie poleceniem <mark style="background-color: #87fffd">make menuconfig</mark> włączyliśmy menu konfiguracyjne i dokonalismy następujących zmian:
- toolchain ustawiliśmy na external
- cofnęliśmy zmiany z pierwszej budowy systemu
- ustawiliśmy format systemu plików na ext2

Pełna konfiguracja systemu znajduje sie w pliku .config_ext2

# Pierwsze uruchomienie raspberrypi 4

Po poprawnym podłączeniu komponentów rozpoczęliśmy nasłuchiwanie na porcie USB przy pomocy tio, i włączyliśmy zasilanie płytki. Na ekranie zaczęły pojawiać się logi bootloadera co wskazuje na poprawne działanie. Następnie zalogowaliśmy się przy pomocy loginu root. Używając polecenia <mark style="background-color: #87fffd">udhcpc</mark> uzyskalismy adres IP dla RPI4. Poleceniem ping przetestowaliśmy połączenie sieciowe.

# Wgranie zbudowanego obrazu na RPI4

Uruchomiliśmy python server używając komendy <mark style="background-color: #87fffd">pytohn3 -m http.server</mark> na komputerze. Przy pomocy polecenia <mark style="background-color: #87fffd">mount /dev/mmcblk0p1 /mnt</mark> zamontowaliśmy partycję 1 karty w katalogu mnt na RPI4. Za pomocą polecenia wget przenieśliśmy wymagane pliki stworzone przez Buildroot na partycję 1 dyskietki do katalogu /user.

# Uruchomienie wgranego obrazu

Aby uruchomić obraz wykonaliśmy komendę reboot i przy włączaniu RPi4 przytrzymaliśmy przycisk SW4 aby zamiast systemu ratunkowego uruchomić nasz wgrany system.

## Ramdysk
W celu sprawdzenia działania systemu plików w ramdysku zastosowaliśmy poniższe polecenia:
``` 
# pwd
/root
# mkdir test
# ls
test 
```
Nastepnie po ponownym uruchomieniu systemu folder zniknął:

```
# pwd
/root
# ls
# 
```

## Ext2
Obraz Image jest mniejszy ze względu na fakt, iż w tym przypadku system plików nie jest wgrywany do RAMu, przez co nie ma potrzeby jego odwzorowania w obrazie systemu. 

W tym przypadku użylismy komendy <mark style="background-color: #87fffd">dd if=rootfs.ext2 of=/dev/mmcblk0p2 bs=4096</mark>, aby podpiąć system plików.

W celu sprawdzenia działania systemu plików ext2 zastosowaliśmy poniższe polecenia:
``` 
# pwd
/root
# mkdir test
# ls
test 
```
Nastepnie po ponownym uruchomieniu systemu folder nie zniknął:

```
# pwd
/root
# ls
test 
```

