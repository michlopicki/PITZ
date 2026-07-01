# Dziennik prac
Luźne obserwacje, decyzje projektowe, ślepe uliczki.

***

### Biblioteka OSM
Zapoznałem się z biblioteką OSM, trochę się pobawiłem handlerami, tagami i konstrukcją grafu. 
Napisałem prosty program liczący wieerzchołki i wczytane drogi.

Przerobiłem pbf na zwykły graf ze współrzędnymi i listą sąsiedztwa. Na nim będę dalej pracował

---
### Przetwarzanie pbfów
Próbowałem parsować mapy za każdym razem, ale to zajmowało dużo czasu więc napisałem funkcje do serializacji grafu i wczytywania grafu z pliku binarnego `.graph`.

---
### Dijkstra
Napisałem prostego Dijkstrę, który liczy trasę z Rynku do kopalni soli w Wieliczce.

---
### GeoJSON
LLM wygenerował funkcję `save_to_geojson()` do zapisywania do pliku geoJSON oraz `index.html`, 
żeby można było wyświetlić wyliczoną trasę na mapie w przeglądarce.

---
### Refactoring
Przeprowadziłem refaktoring kodu. 
Podzieliłem projekt na odpowiednie pliki w katalogu `src` i `include`. 
Dodałem opis i strukturę tych plików w `README.md`. 
Zautomatyzowałem uruchamianie, napisałem instrukcję oraz skrypty w `README.md`.

---
### Przygotowanie pod Benchmark
Przygotowałem funkcję `time_of_algorithm` która mierzy czas wykonania funkcji.
Wykorzystam ją do porównania czasu różnych algorytmów.

---
### A*
Napisałem A* który właściwie był tylko lekkim przerobieniem Dijkstry (o heurystykę celu), a już zmniejszył czas.

---
## ALT

### Landmarki
Zacząłem od stworzenia struktury landmarków i napisania serializatora, żeby nie liczyć ich za każdym razem.
Na razie losuje Landmarki ale potem zmienie na wybieranie najdalszych od siebie. 
Policzyłem landmarki dla Małopolski, 
ale jak próbowałem policzyć landmarki dla całej polski to komputer zacinał się na pierwszym i liczył w nieskończoność.
Musiałem przerzucić się na serwer studencki miracle.tcs.uj.edu.pl, 
na którym policzenie landmarków dla Polski zajęło około 25 minut.
Plik z Landmarkami zajmuje ok 10 GB i jest problem z pamięcią na serwerze. 

Jak kiedyś wspominali na zejęciach że na student.tcs.uj.edu.pl jest doadkowe 64GB.
Rzeczywiście to znalazłem i tam bez problemu zmieściły się wszystie mapy, landmarki i grafy dla Polski.

### Nie Unordered Map
Postanowiłem przerobić sposób przechowywania grafu. 
Unordered map jest bardzo wygodny, ale nie wydajny (rozrzucony po pamięci) i ma dodatkowy narzut pamięci.
Lepiej jest przy wczytywaniu i budowaniu grafu zmapować ID i ustawić je po kolei.


### ALT właściwy
Napisałem ALT, po problemach z Landmarkami sam algorytm był dość prosty do napisania. 
Bez żadnych optymalizacji (w tym losowe landmarki) porównanie na trasie z rynku w Krakowie do Odargowa nad morzem wygląda tak:

| Dijkstra  | A*    | ALT   |
|-----------|-------|-------|
| 10.04s    | 3.86s | 1.65s |

### Lepsze landmarki
Troche pobawiłem się z wyborem landmarków i ostatecznie zdecydowałem się wybrać je ręcznie na granicy Polski:

![](landmarki.png)

I rzeczywiście po wybraniu, a nie losowaniu landmarków szukanie trasy przyspieszyło o około 20 %

---
## Benchmark

Dodałem opcję Benchmarku algorytmów, żeby dobrze sprawdzać, 
czy różne heurystyki i nowe algorytmy rzeczywiście i o ile przyspieszają
```shell
make benchmark
```
wynik dla 50 par losowych punktów na zaklepanych do tego momentu algorytmach:

| Algorithm | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|-----------|----------------|---------------------|---------------------|
| Dijkstra  | 276.82         | 5536.41             | 1.00x               |
| A*        | 89.34          | 1786.77             | 3.10x               |
| ALT       | 45.87          | 917.41              | 6.03x               |

---
### Active Landmarks
Zmodyfikowałem ALT tak aby statycznie wybierał najbardziej przydatne landmarki.
Kilka pierwszych prób pogarszało czas, aż w końcu udało się zbić średni czas o 10 ms.
Niezbyt dużo, ale zawsze coś.

| Algorithm    | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------|----------------|---------------------|---------------------|
| Dijkstra     | 266.01         | 5320.15             | 1.00                |
| A*           | 84.83          | 1696.60             | 3.14                |
| ALT          | 43.81          | 876.20              | 6.07                |
| ALT (Active) | 43.28          | 865.61              | 6.15                |

---
### Dwukierunkowy ALT (dwukierunkowy A* w wersji spójnej)

Coś jest zdecydowanie nie tak bo wyniki po napisaniu dwukierunkowego ALT wyglądają tak:

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 297.52         | 5950.40             | 1.00                |
| A*                 | 91.59          | 1831.75             | 3.25                |
| ALT                | 58.59          | 1171.72             | 5.08                |
| ALT (Active)       | 46.93          | 938.68              | 6.34                |
| ALT (Bidir Active) | 45.44          | 908.88              | 6.55                |

Wrócę do wyboru Landmarków

---
### Wybór Landmarków podejście 3
Sprawdzam co się stanie jak wybiorę 64 landmarki losowo

To zajęło na studencie 32' i 38GB
i spowolniło wyniki ... (za to bidir jest teraz szybszy o 100 ms).

Wydaje mi się, że problem teraz leży w cache misses, albo wykorzystuje cały RAM (ale to raczej nie)

Nowy pomysł jest taki, że zostwiam 16 wybranych na obwodzie a 16 losuje (może w przyszłości zrobię techniką avoid)

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 273.75         | 5474.99             | 1.00                |
| A*                 | 84.41          | 1688.12             | 3.24                |
| ALT                | 49.66          | 993.12              | 5.51                |
| ALT (Active)       | 49.95          | 998.95              | 5.48                |
| ALT (Bidir Active) | 40.74          | 814.78              | 6.72                |
---
### Poprawa Cache misses
#### 1. Zmiana numeracji wierzchołków algorytmem Mortona *Pomysł i pomoc w realizacji - LLM* 
Zmiana numeracji wierzchołków tak, aby sąsiadujące geograficznie wierzchołki miały bliski numer.
Po zmianie numeracji wszystko poza bidirectional się poprawiło i to całkiem sporo (ALT z ~1s na ~0.6s).

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 240.34         | 4806.79             | 1.00                |
| A*                 | 61.17          | 1223.41             | 3.93                |
| ALT                | 31.82          | 636.44              | 7.55                |
| ALT (Active)       | 30.04          | 600.72              | 8.00                |
| ALT (Bidir Active) | 40.86          | 817.14              | 5.88                |

#### 2. Tworzenie wektorów raz w main 
Drugi pomysł jest taki, żeby wektory tworzyć w mainie raz (narzut przy tworzeniu wektorów jest spory).
Dodatkowo zapisywać które wierzchołki zmieniłem i resetuje po każdym algorytmie.
To była bardzo duża refaktoryzacja, więc przy mechanicznych czynnościach pomógł mi LLM.

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 220.83         | 4416.58             | 1.00                |
| A*                 | 49.13          | 982.65              | 4.49                |
| ALT                | 8.72           | 174.36              | 25.33               |
| ALT (Active)       | 12.06          | 241.14              | 18.32               |
| ALT (Bidir Active) | 7.67           | 153.34              | 28.80               |

Elegancko, osiągnąłem prawie 30 krotne przyspiesznie względem dijkstry.
Coś dalej jest nie tak z wyborem aktywnych landmarków, bo spowalnia to algorytm (chyba coś robię źle).
Sprawdzę jak szybko działa bidir bez aktywnych landmarków

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 216.98         | 4339.69             | 1.00                |
| A*                 | 47.50          | 950.03              | 4.57                |
| ALT                | 8.79           | 175.81              | 24.68               |
| ALT (Active)       | 11.84          | 236.85              | 18.32               |
| ALT (Bidir)        | 8.78           | 175.68              | 24.70               |
| ALT (Bidir Active) | 7.68           | 153.57              | 28.26               |

#### 3. Sąsiedzi
Dodatkowo można by zmienić strukturę trzymania grafu na pojedynczy vector z sąsiadami i vector początków.
To by spowodowało dużą oszczędność pamięci (bo graf jest rzadki).
Już tego nie będę zmieniał bo by trzeba zrobić nową refaktoryzację, a z wyników jestem dość zadowolony.

W ogóle trzeba było nad tym pomyśleć na początku, bo teraz każda zmiana struktur dość dużo kosztuje

----------------------------

## Ostateczne wyniki
Oto ostateczne wyniki na 1000 testów puszczonych na serwerze studenckim:

| Algorithm          | Total Time (s) | Avg Time/Query (ms) | Speedup vs Dijkstra |
|--------------------|----------------|---------------------|---------------------|
| Dijkstra           | 4829.39        | 4829.39             | 1.00                |
| A*                 | 1219.02        | 1219.02             | 3.96                |
| ALT                | 395.14         | 395.14              | 12.22               |
| ALT (Active)       | 405.42         | 405.42              | 11.91               |
| ALT (Bidir)        | 205.18         | 205.18              | 23.54               |
| ALT (Bidir Active) | 180.22         | 180.22              | 26.80               |
