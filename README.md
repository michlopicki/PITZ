# PITZ @ TCS

## Opis
Poniższy projekt to piaskownica do testowania i porównywania różnych algorytmów szukania majkrótszych dróg. 
Biorę dane z OpenStreetMap, przerabiam je na graf, a potem sprawdzam, jak szybko różne algorytmy wyznaczają trasę z punktu A do punktu B.
Docelowo będzie to biblioteczka różnych algorytmów nawigacyjnych. 

Wyznaczoną trasę zapisuję do pliku `GeoJSON` więc można ją wyświetlić na mapie w przeglądarce.

Program można uruchomić w dwóch trybach:

- podstawowy - wylicza trasę pomiędzy punktami (wszystkimi algorytmami z podaniem czasu) i wyświetla ją w przeglądarce.
- benchmark - testowanie czasu algorytmów i ich wariantów na losowych parach punktów

## Cel projektu
Porównanie kilku różnych algorytmów (i heurystyk) wyznaczających trasy pomiędzy punktami w Polsce. 

## Struktura projektu
```
PITZ/       
├── data/                    
│   ├── *.osm.pbf            # Mapa z OpenStreetMap
│   ├── *.graph              # Zserializowany binarny graf
│   └── *.landmarks          # Zserializowane landmarki do ALT
├── include/            
│   ├── global.hpp           # Globalna zmienna VERBOSE
│   ├── graph_struct.hpp     # Definicje struktur (Node, GraphNode, Edge, Graph)
│   ├── builder.hpp          # Klasa budująca graf z pbf
│   ├── benchmark.hpp        # Funkcje do porównywania czasów
│   ├── map_tools.hpp        # Dodatkowe narzędzia
│   ├── serializer.hpp       # Funkcje do zapisu/odczytu binarnego grafu
│   ├── web_tools.hpp        # Funkcje do rysowania mapy na stronie
│   │                        # Funkcje szukająca najkrótszej trasy z poszczególnymi algorytmami:
│   ├── dijkstra.hpp
│   ├── a_star.hpp
│   ├── alt.hpp
│   ├── alt_active_ld.hpp
│   ├── alt_bidir.hpp
│   └── alt_bidir_active.hpp
├── src/                     
│   ├── main.cpp             # Główna logika
│   ├── *.cpp                # Odpowiednie implementacje funkcji
├── web/     
│   ├── index.html           # HTML do wyświetlania trasy na mapie na stronie             
│   └── route.geojson        # Wynikowy plik trasy wyświetlany na stronie
│
├── README.md                # Cel, zakres, instrukcja uruchomienia, opis danych
├── dziennik-prac.md         # Luźne obserwacje, decyzje projektowe, ślepe uliczki
└── koncowe-podsumowanie.md  # Wnioski, ograniczenia rozwiązania, pomysły na dalszy rozwój
```

## Przed uruchomieniem
zainstaluj [protozero](https://github.com/mapbox/protozero) i 
[libosmium](https://github.com/osmcode/libosmium) -> 
[instrukcja](https://osmcode.org/libosmium/manual.html)

pobierz potrzebne mapy (POLSKA):
```shell
make maps
```

## Run
Przy pierwszym uruchomieniu zostanie sparsowany plik pbf i wykonany preprocessing ALT, przy kolejnych graf i landmarki będą wczytywane z pliku binarnego.

Aby urchomić w wersji liczenia trasy pomiędzy dwoma punktami i wyświetlenia w przeglądarce
```shell
make
```
Lub puść benchmark (domyślnie 100 testów na losowych parach punktów)
```shell
make benchmark
```
### Otwórz wyliczoną trasę w przeglądarce
Wystartuj serwer na porcie 8000
```shell
cd web
python3 -m http.server 8000
```
Otwórz stronę na lokalnym serwerze
```shell
cd web
open http://localhost:8000
```
## Clean
```shell
make clean
```

## Użycie LLM
Z założenia użyte tylko jako narzędzie do szukania informacji/dokumentacji i narzędzie do refaktoryzacji, 
jeżeli czegoś jest autorem, lub współautorem to piszę o tym w dzienniku prac.
