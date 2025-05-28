# Wproawdzenie
W ramach zajęć przygotowaliśmy projekt realizujący pomiar z dwóch kanałów przetwornika ADC i wypisujący odczytaną wartość na ekran LCD oraz konoslę raspberry PI. Gotowy projekt zaprezentwano na zdjęciach poniżej.

<img src="./20250528_173144.jpg"/>
<img src="./20250528_173151.jpg"/>

# Schemat połączeń

<img src="./fritzing_schema.png"/>

# Opis rozwiązania

Stworzylismy pakiet OpenWRT, analogicznie do zadania trzeciego, obsługujący komunikajcę z ekranem LCD oraz przetwornikiem ADC przy pomocy magistrali I2C. Program działa na zasadzie okresowego próbkowania przetwronika działającego w trybie one-shot. W opraciu o dostarczona bibliotekę lcd.h utworzyliśmy funkcję do pisania po ekranie zgodną z założeniami projektu. Program po każdej odczytanej konwersji sprawdza, czy wynik został poprawnie odczytany i w przypadku błedu informuje użytkownika o problemie. W przypadku, gdy nie zostaną utworzone odpowiednie deskryptory plików do komunikacji z magistralą I2C program kończy się niepowodzeniem. Przetwornik ADC otrzymuje dane o położeniu joysticka tylko w połowie jego zakresu.