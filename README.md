# PITZ @ TCS

## Opis
Poniższy projekt to piaskownica do testowania i porównywania różnych algorytmów szukania majkrótszych dróg. 
Biorę dane z OpenStreetMap, przerabiam je na graf, a potem sprawdzam, jak szybko różne algorytmy wyznaczają trasę z punktu A do punktu B.
Docelowo będzie to biblioteczka różnych algorytmów nawigacyjnych. 

Wyznaczoną trasę zapisuję do pliku `GeoJSON` więc można ją wyświetlić na mapie w przeglądarce.

## Cel projektu
Porównanie kilku różnych algorytmów wyznaczających trasy i przetestowanie ich na różnych mapach. 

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
│   │                        # Funkcje szukająca najkrótszej trasy:
│   ├── dijkstra.hpp
│   ├── a_star.hpp
│   └── alt.hpp
│
├── src/                     
│   ├── main.cpp             # Główna logika
│   ├── *.cpp                # Odpowiednie implementacje funkcji
├── web/                     
│   └── route.geojson        # Wynikowy plik trasy wyświetlany na stronie
│
├── README.md                # Cel, zakres, instrukcja uruchomienia, opis danych
├── dziennik-prac.md         # Luźne obserwacje, decyzje projektowe, ślepe uliczki
├── raport-z-eksperymentow.md# Krótki dokument opisujący metodykę, analizę wyników i wnioski z przeprowadzonych prób
└── koncowe-podsumowanie.md  # Wnioski, ograniczenia rozwiązania, pomysły na dalszy rozwój
```

## Przed uruchomieniem
pobierz potrzebne mapy:
```shell
make maps
```

## Run
```shell
make
```
Lub puść benchmark
```shell
make benchmark
```
### Otwórz wyliczoną trasę w przeglądarce
wystartuj serwer na porcie 8000
```shell
cd web
python3 -m http.server 8000
```
otwórz stronę na lokalnym serwerze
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
