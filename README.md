# UDP Amplification Scanner

Narzędzie sieciowe służące do analizy podatności na ataki typu **Amplification DDoS**. Aplikacja skanuje zadany zakres adresów IP, wysyłając specyficzne pakiety do usług UDP i obliczając współczynnik wzmocnienia (amplification factor) na podstawie odpowiedzi.

## Funkcjonalności

Program obsługuje skanowanie trzech głównych protokołów wykorzystywanych w atakach amplifikacyjnych:

1.  **Memcached** (Port `11211`)
    * Wysyła binarny pakiet z komendą `stats`
2.  **NTP** (Port `123`)
    * Testuje podatność na komendę `monlist`
    * Testuje podatność na komendę `readvar`
3.  **SNMP** (Port `161`)
    * Wysyła zapytania `GetBulk` / `GetNext` przy użyciu community string `public`
4.  **DNS** (Port `53`)
    * Wysyła standardowe zapytanie DNS typu `TXT`
    * Zapytanie dotyczy jednej domeny

## Wymagania

* **System operacyjny:** Linux / WSL (Windows Subsystem for Linux)
* **Kompilator:** GCC lub Clang obsługujący standard **C++20**
* **CMake:** Wersja minimum 3.20
* **Biblioteki:** Boost
* **Docker:** Do uruchomienia środowiska testowego

### Instalacja zależności (Ubuntu/Debian/WSL)

```bash
sudo apt-get update
sudo apt-get install build-essential cmake libboost-all-dev