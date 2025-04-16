# Testowanie programu na komputerze roboczym
Po pobraniu archiwum z platformy leon rozpakowaliśmy je w folderze roboczym, a następnie przy pomocy polecenia `export PATH="/home/student-pl/Pulpit/lab_4/skps_lab4_student/cw4_owrt_pkg/cwicz4mak/src:$PATH"` dodaliśmy folder do zmiennej PATH. Następnie poleceniem `make` zbudowaliśmy projekt i przetestowaliśmy go poleceniem `cw4a 3 100 10000 1`. Ze względu na poprawność działania programu przeszliśmy do kolejnej części ćwiczenia.

# Przygotowanie pakietu OWRT
W folderze roboczym wywowałaliśmy polecenie `make clean` aby uprzątnąć efekty poprzedniej kompilacji. Tak jak w ramach laboratorium 3 skompilowaliśmy pakiet OWRT, a następnie przy użyciu python serwer pobraliśmy go na RPI4 i zainstalowaliśmy. Dodatkowo przy pomocy menedżera pakietów `opkg` pobraliśmy pakiety `stress-ng` oraz `htop`, które posłużyły nam przy sprawdzaniu czy zmiana liczby rdzeni dostępnych na RPI4 była skuteczna oraz do generowania obciążenia procesora.

# Ustalanie granicznej wartości czasu przetwarzania
W ramach tego ćwieczenia dla różnych parametrów startowych RPI4 poszukiwaliśmy granicznego czasu przetwarzania widocznego przy wzroście opóźnienia przetwarzania pakietów. Wyniki naszych badań prezentuje poniższa tabela:
|   Wariant	|Wartość graniczna   	|
|---        	|---            	|
|Wariant 1   	|1.000.000   	    |
|Wariant 2   	|1.000.000   	    |
|Wariant 3   	|1.500.000          |
|Wariant 4   	|2.000.000          |

# Rozkład otrzymanych wyników
Dla wartości wynoszących połowę przedstawionych w powyższej tabeli utworzyliśmy histogramy wizualizujące rozkład czasu dostarczania danych. Zostały one wygenerowane programem `plotter.py`.
<img src="./Wariant 1.png"/>
<img src="./Wariant 2.png"/>
<img src="./Wariant 3.png"/>
<img src="./Wariant 4.png"/><br>
Brak obciążenia, większa liczba rdzeni oraz mniejsza liczba klientów redukowały czas opóźnienia.


# Aktywne oczekiwanie
W tym ćwiczeniu zrealizowaliśmy mechanizm aktywnego oczekiwania w dostarczonym wcześniej kodzie. Dla jednego procesu aktywnie oczekującego oraz dla wszystkich procesów aktywnie oczekujących nasze poprawki znajdują się odpowiednio w plikach `cw4b_1_proc.c` i `cw4b_all_proc.c`.
Dla zmienionych wersji algorytmu przygotowaliśmy wykresy wizualizujące ich działanie w ustawieniach zgodnych z 3 wariantem podpunktu 3 tego laboratorium.
<img src="./Zadanie 5 1 aktywne oczekiwanie.png"/><br>
Jak widać na powyższym wykresie proces aktywnie oczekujący miał częściej znacznie mniejsze opóźnienie niż w przypadku gdy wszystkie procesy oczekiwały pasywnie.

<img src="./Zadanie 5 wszystkie aktywne oczekiwanie.png"/><br>
Podobnie sytuacja wygląda w przypadku gdy wszystkie procesy oczekiwały aktywnie, znacznie częściej mogły one liczyć na krótsze czasy przetwarzania danych.

Wynika to z faktu, że przy krótkim oczekiwaniu procesu na działanie wybudzenie go jest kosztowne, w tym wypadku lepszym wyborem jest aktywne oczekiwanie.