# Zespół: 1

# Grupa: LK4

# Osoby:

- Kacper Szymański (KacperSzymanski23/MarekM-660)
- Maciek Styczeń (Maciejroznica)
- Wiktor Malec (notsovector)

## Instrukcja do kompilacji programu:

### Do kompilacji programu wymagane są nastepujące biblioteki i programy:

- Meson build system (https://mesonbuild.com/) - do system budowania programu
  - Git (https://git-scm.com/) - pobieranie zależności z repozytoriów
  - pkg-config-lite (https://sourceforge.net/projects/pkgconfiglite/) - znajdowanie zależności w systemie
- Qt (https://www.qt.io/) - framework do tworzenia GUI, wymagana wersja: 6.10.1
- Tracy (https://github.com/wolfpld/tracy) - do monitorowania wydajności programu, pobierane automatycznie podczas kompilacji
- TagLib (https://taglib.github.io/) - do otrzymywania tagów z plików, pobierane automatycznie podczas kompilacji
- Qlementine (https://github.com/KacperSzymanski23/qlementine) - stylowanie programu, pobierane automatycznie podczas kompilacji
- Qlementine-Icons (https://github.com/KacperSzymanski23/qlementine-icons) - ikony programu, pobierane automatycznie podczas kompilacji

### Kompilator:

Do kompilacji programu wykorzystany jest kompilator wspierający standard C++20.

### Konfiguracja i instalacja zależności:

Gdy zależności są już zainstalowane w systemie konieczne jest dodanie następujących katalogów do zmiennych srodowiskowych:

- PKG_CONFIG_PATH ustawiamy na <ścieżka miejsca gdzie Qt jest zainstalowane>\6.10.1\< nazwa wybranego kompilatora np. mingw_64 >\lib\pkgconfig np. C:\Qt\6.10.1\mingw_64\lib\pkgconfig
- PKG_CONFIG_LIBDIR taksamo jak PKG_CONFIG_PATH
- PATH dodajemy ścieżki do plików wykonywalnych narzędzi:
  - Qt < ścieżka do Qt >\6.10.1\ < nazwa wybranego kompilatora np. mingw_64 >\bin np. C:\Qt\6.10.1\mingw_64\bin
  - Meson < ścieżka do Meson >\bin np. C:\meson\bin
  - Git < ścieżka do Git >\bin np. C:\Program Files\Git\bin
  - Pkg-config-lite < ścieżka do Pkg-config-lite >\bin np. C:\pkg-config-lite\bin

### Kompilacja programu:

Teraz możemy zbudować program z pomocy IDE CLion.

### Uruchomienie programu:

Po zbudowaniu programu należy skopiować następujące pliki do katalogu z programem:

- libqlementine.dll z katalogu build\subprojects\qlementine\lib\
- libqlementine-icons.dll z katalogu build\subprojects\qlementine-icons\souces\
- libtag-2.dll z katalogu build\subprojects\taglib-2.1.1\taglib\
