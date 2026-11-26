# randomtools

Eine Sammlung von Kommandozeilenwerkzeugen rund um Zufallszahlen: erzeugen,
aus unterschiedlichen Quellen gewinnen, statistisch prüfen und für Demo-
und Lehrzwecke einsetzen. Entstanden 2008/2009 im Umfeld von c't (Heise
Zeitschriften Verlag), Autor Oliver Lau.

**Hinweis:** Diese Software wurde zu Lehr- und Demonstrationszwecken
erstellt. Mehrere der enthaltenen Generatoren (LCG, MWC, Mersenne-Twister
mit eigener, nicht standardkonformer Seed-Initialisierung etc.) sind
bewusst didaktisch und **nicht** für sicherheitsrelevante Anwendungen
geeignet. Für kryptographisch sichere Zufallszahlen in echten Projekten
`/dev/urandom`, `openssl rand`, `std::random_device`/`getrandom()` oder
eine dedizierte CSPRNG-Bibliothek verwenden.

## Module

| Verzeichnis       | Zweck |
|--------------------|-------|
| `gen/`, `rng/`     | `ct-rng` – Kommandozeilentool, das Zufallszahlen mit verschiedenen Generatoren erzeugt (Mersenne-Twister, LCG, MWC, Blum-Blum-Shub, Hardware-RNGs wie VIA PadLock) |
| `rng-analyzer/`    | Bindet die erzeugten Daten an die [TestU01](http://simul.iro.umontreal.ca/testu01/tu01.html)-Testsuite an |
| `rng-assessor/`    | `ct-rng-assessor` – eigene statistische Tests (Monobit, Chi-Quadrat, Autokorrelation, Poker, …) zur Qualitätsbewertung einer Zufallszahlenquelle |
| `randcam/`         | Gewinnt Entropie aus dem Bildrauschen einer Webcam (OpenCV) |
| `lotto/`           | Lottozahlen-Generator |
| `pfeil-und-bogen/` | Simulation/Demo (Boost::Math) |
| `bin2asc/`, `bin2bits/` | Hilfswerkzeuge zur Umwandlung binärer Zufallsdaten in Text-/Bit-Darstellung |
| `chisqtable/`      | Gibt Schwellenwerte der Chi-Quadrat-Verteilung aus |
| `test/`            | Header mit den statistischen Testformeln, die `rng-assessor` nutzt |

Fremdbibliotheken (nicht Teil dieses Projekts, siehe deren eigene
Lizenzen): `TestU01` (Git-Submodule, siehe unten). `bzip2-1.0.5` und
`pthreads-win32` waren früher ebenfalls vendort; Ersteres nutzt inzwischen
die System-`libbz2`, Letzteres wurde überflüssig, nachdem die ehemalige
`threadpool/`-Bibliothek (die einzige Nutzerin) komplett entfernt wurde, da
kein anderes Modul sie tatsächlich einband. Das vendorte `getopt/` wurde
ebenfalls entfernt: Alle Tools includen `<getopt.h>` (Winkelklammern), nicht
die vendorte Version – auf Linux/macOS stellt bereits die libc eine
kompatible `getopt_long()`-Implementierung bereit.

## Installation

### Submodule holen

`TestU01` liegt als Git-Submodule vor und muss vor dem ersten Build
geholt werden:

```bash
git submodule update --init --recursive
```

`rng-analyzer/` linkt gegen `libtestu01`/`libprobdist`/`libmylib` aus dem
TestU01-Submodule. TestU01 generiert seine öffentlichen Header (`unif01.h`,
`bbattery.h`, …) und diese drei Bibliotheken erst bei seinem eigenen Bau aus
`.tex`-Quellen (Werkzeug `tcode`); dafür muss einmalig im Submodule selbst
gebaut werden, bevor `rng-analyzer` per CMake konfiguriert werden kann:

```bash
cd TestU01
autoreconf -fi   # falls configure fehlt
CFLAGS="-std=gnu89 -g -O2" ./configure
make
cd ..
```

`autoreconf` meldet dabei etliche "obsolete macro"-Warnungen (z.B. zu
`AC_CONFIG_HEADER`, `AC_PROG_LIBTOOL`) – das ist TestU01s eigene,
unveränderte `configure.ac` und harmlos, kein Build-Fehler.

Das `CFLAGS="-std=gnu89"` ist nötig, weil Teile von TestU01 (z.B.
`uknuth.c`) Funktionen noch im alten K&R-Stil ohne Prototypen definieren.
Das war unter C89 gültig, wird von aktuellen Clang-Versionen mit ihrem
neueren Standard-Dialekt (gnu17/gnu23) aber nicht mehr akzeptiert und
bricht mit Fehlern wie `error: unknown type name 'aa'` ab. Da es sich um
unveränderten Code im Submodule handelt, wird das über das Compiler-Flag
und nicht durch einen lokalen Patch gelöst.

Das Projekt ist von Autotools auf CMake umgestellt worden; die alten
`configure.ac`/`Makefile.am`/`aclocal.m4`-Dateien sind entfernt. Auf CMake
portiert sind inzwischen alle Module: `rng-assessor/` (inkl. des dafür
nötigen Hilfsmoduls `test/`), `rng-analyzer/`, `gen/`+`rng/` (`ct-rng`),
`lotto/`, `bin2asc/`, `bin2bits/`, `chisqtable/`, `pfeil-und-bogen/` (nur
mit Boost) und `randcam/` (nur mit OpenCV und OpenSSL). `randcam/` nutzte
ursprünglich die alte OpenCV-1.x-C-API (`IplImage`, `CvCapture`,
`cv.h`/`highgui.h`), die in aktuellen OpenCV-Versionen (4.x/5.x) ersatzlos
entfernt wurde; das Modul wurde dafür auf die moderne
`cv::Mat`/`cv::VideoCapture`-API portiert. Die alte VS2008-Solution und sämtlicher
sonstige Windows-only-Code (`pthreads-win32`, `compat-win32.*`, der tote
`benchmark.*`-Baustein in `rng-assessor/` etc.) wurden entfernt; das
Projekt zielt inzwischen nur noch auf Linux/macOS. Die ehemalige
`threadpool/`-Bibliothek (std::thread-basierter Thread-Pool) wurde ebenfalls
komplett entfernt, da sie von keinem anderen Modul tatsächlich genutzt wurde.
Gleiches gilt für `timer/`: Die darüber angebotene Zeitmessung war über das
`TESTTIMING`-Makro abgeschaltet und wurde nirgends aktiviert – statt sie zu
modernisieren, wurde sie inklusive der toten `#ifdef TESTTIMING`-Stellen in
`rng-assessor/` ersatzlos entfernt. Bei der CMake-Migration von `rng/` kamen
weitere tote Windows-only-Zweige in `rng.cpp` zum Vorschein (`--gen-crypt-win32`
über `CryptGenRandom`, ein nur unter `_WIN32`+`_MSC_VER` erreichbarer
TPM-Pfad über `HAVE_TPM`) – auch diese wurden ersatzlos entfernt.

### CMake (alle Module)

Voraussetzungen: CMake ≥ 3.16, ein C++17-Compiler, `libbz2` (für
`rng-assessor`s Kompressions-Test), `libgmp` (für den Blum-Blum-Shub-Generator
in `gen/`, den `rng` und `lotto` nutzen), optional Boost (für den
NIST-Monobit-Test in `rng-assessor` sowie für `rng --gen-boost-mt19937`;
ohne Boost werden diese Teile übersprungen) und optional OpenSSL (für
`rng --gen-openssl`; ohne OpenSSL wird dieser Generator ausgeblendet).
`pfeil-und-bogen/` (nutzt `Boost::Math`) wird nur gebaut, wenn Boost
gefunden wurde. `randcam/` (Kamerazugriff via OpenCV, SHA-256-Hashing via
OpenSSL) wird nur gebaut, wenn beide Abhängigkeiten gefunden werden;
fehlt eine davon, wird es beim Konfigurieren übersprungen.

`rng-analyzer` wird nur gebaut, wenn das TestU01-Submodule bereits wie oben
beschrieben selbst gebaut wurde (CMake sucht dessen generierte Header und
die statischen Bibliotheken `libtestu01.a`/`libprobdist.a`/`libmylib.a` in
`TestU01/*/.libs/`); fehlt das, wird `rng-analyzer` beim Konfigurieren
übersprungen (Hinweis in der CMake-Ausgabe), der Rest des Builds läuft
trotzdem durch.

```bash
cmake -S . -B build
cmake --build build -j
./build/rng-assessor/rng-assessor <Zufallszahlendatei>
./build/rng-analyzer/rng-analyzer --fips140-2 --no-plot <Zufallszahlendatei>
./build/rng/rng --gen-mt19937 -n 20 -o zufallszahlen.bin
./build/lotto/lotto -n 5
```

## Lizenz

Siehe [LICENSE](LICENSE). Die eingebundene Fremdbibliothek
`TestU01` steht unter ihrer eigenen Lizenz (siehe das `TestU01`-Submodule).
