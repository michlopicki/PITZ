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
