# Instalacja OpenWRT SDK
Ze strony <a href="https://downloads.openwrt.org/releases/23.05.3/targets/bcm27xx/bcm2711/openwrt-sdk-23.05.3-bcm27xx-bcm2711_gcc-12.3.0_musl.Linux-x86_64.tar.xz">OpenWRT SDK</a> pobraliśmy środowisko OenWRT SDK i rozpakowaliśmy je w folderze roboczym.

# Zadanie 1
Pobraliśmy wskazane w treści zadania archiwum tar.xz i wypakowaliśmy jego zawartość do katalogu roboczego. Następnie do pliku feeds.conf.default dodaliśmy linijkę: feed config src-link skps /home/student-pl/Pulpit/lab/WZ_W03_przyklady/demo1_owrt_pkg prowadzącą do folderu z pobranami plikami. Następnie w folderze ze środowiskiem OpenWRT SDK uruchomiliśmy komendy w celu aktualizacji listy pakietów:
```bash
./scripts/feeds update -a
./scripts/feeds install -p skps -a
```
Po następnym wykonaniu  `make menuconfig` w polu `Examples` pojawiły się znajdujące w katalogu pakiety `demo1` oraz `demo1mak`.
Uruchomiliśmy komendę `make package/<nazwa pakietu>/compile` celem kompilacji pakietów. Utworzone w ten sposób pakiety zostały przez nas przeniesione na RPI4 przy pomocy narzędzi wget oraz python http.server. Na maszynie zostały one zainstalowane przy pomocy polecenia `opkg install <nazwa pakietu>`. Oba zadziałały poprawnie.

# Zadanie 2
Z platformy LEON zostały przez nas pobrane pliki do zadania drugiego. Po rozpakowaniu utworzyliśmy strukturę folderów analogiczną do pakietu `demo1mak`. Utworzony w ten sposób pliki Makefile znajdują się w repozytorium wraz z odpowiadającą im strukturą. Szczególnie ważnym punktem w tym zadaniu było dodanie pola `DEPENDS` w Makefile'u pakietu worms w celu wprowadzenia jego zależności od biblioteki `ncurses`. Kompilacja i instalacja tych pakietów została przez nas przeprowadzona analogicznie do zadania perwszego.

# Zadanie3
Celem zadania trzeciego było przeprowadzenie debugowania zdalnego. W tym celu na maszyni RPI4 wykonalismy następujace polecenia:
```bash
opkg uodate
opkg install gdb gdbserver
```
Następnie w zależności od pliku uruchomiliśmy następujace polecenia:
1. na RPI4:
    `gdbserver :9000 /usr/bin/bug<numer programu>`
2. na komputerze stacjonarnym:
    `./scripts/remote-gdb 10.42.0.188:9000 ./build_dir/target-aarch64_cortex-a72_musl/buggy-1.0/.pkgdir/buggy/usr/bin/bug<numer programu>`
Po tak przygotowanym debugerze przeszliśmy do poszukiwania błędów. W tym celu użyliśmy następujących poleceń:
1. break - celem utworzenia pułapki w konkretnej linii pliku:
```gdb
(gdb) break 8    
Breakpoint 2 at 0x4004c4: file buggy/bug2.c, line 8.
(gdb) continue 
Continuing.

Breakpoint 2, main () at buggy/bug2.c:8
8	in buggy/bug2.c
(gdb) continue 
Continuing.

Breakpoint 2, main () at buggy/bug2.c:8
8	in buggy/bug2.c
(gdb) continue 
Continuing.
```
2. praca krokowa przy pomocy step oraz next:
```gdb
(gdb) display i
1: i = 3
(gdb) step
Single stepping until exit from function main,
which has no line number information.
```
```gdb
(gdb) next
8	in buggy/bug2.c
(gdb) next
7	in buggy/bug2.c
(gdb) next
8	in buggy/bug2.c
```
3. podgląd wartości zmiennej przy pomocy print oraz display:
```gdb
(gdb) print table
$1 = {0 <repeats 1000 times>}
```
```gdb
(gdb) display table
1: table = {0, 1, 2, 0 <repeats 997 times>}
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 0 <repeats 996 times>}
(gdb) next
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 0 <repeats 996 times>}
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 0 <repeats 995 times>}
(gdb) next
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 0 <repeats 995 times>}
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 5, 0 <repeats 994 times>}

```
4. Podgląd stosu:
```gdb
(gdb) info frame 
Stack level 0, frame at 0x7ffffffd60:
 pc = 0x40051c in main (buggy/bug3.c:12); saved pc = 0x7ff7f822d8
 source language c.
 Arglist at 0x7ffffffd50, args: 
 Locals at 0x7ffffffd50, Previous frame's sp is 0x7ffffffd60
 Saved registers:
  x29 at 0x7ffffffd50, x30 at 0x7ffffffd58
```
5. Backtrace w celu podejrzenia drzewa wywołań:
```gdb
(gdb) backtrace
#0  main () at buggy/bug2.c:8
```
6. Watchpoint - w celu monitorowania wartości zmiennej:
```gdb
(gdb) watch s1
Watchpoint 2: s1
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "012345678"
New value = "@12345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@12345678"
New value = "@A2345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@A2345678"
New value = "@AB345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@AB345678"
New value = "@ABC45678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABC45678"
New value = "@ABCD5678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCD5678"
New value = "@ABCDE678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDE678"
New value = "@ABCDEF78"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEF78"
New value = "@ABCDEFG8"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEFG8"
New value = "@ABCDEFGH"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEFGH"
New value = "@ABCDEFGHI"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
```