# Podsumowanie
_wnioski, ograniczenia rozwiązania,
pomysły na dalszy rozwój_

----
Poniżej przedstawiam wypunktowane podsumowanie w punktach projektu

## Wnioski

- **Optymalizacja cache** jest najważniejsza. 
Po wynikach w dzienniku prac widać, że optymalizacja doatępu do pamięci przyspieszyła najbardziej.
Więc jeżeli nie zadbamy o dobry dostęp do pamięci, to heurystyki nie wiele nam dadzą.
- **W benchmarku** zdecydowanym zwycięzcą jest ALT dwukierunkowy z wyborem aktywnych landmarków, który bije dijkstrę prawie 30-krotnie.
- **Landmarki** - najlepszym wyborem po przetestowaniu różnych opcji okazał się podział 16 losowych i 16 wybranych ręcznie landmarków na obrzeżach Polski.
- **Aktywne landmarki** nie przyspieszają zwykłego ALT (chyba dlatego, że i tak wszystkie odległości są w cache), ale dwukierunkowego przyspieszają (ok 10%)
- **Dwukierunkowy ALT** osiąga to co powinnien, czyli prawie 2-krotne przyspieszenie
- **Geojson** jest bardzo wygodny do wyświeltania ale poszedłem bardziej w strone benchmarku, można by go w przyszłości bardziej wykorzystać.

## Ograniczenia

- **RAM** to największe ograniczenie sprzętowe, bo dla Polski sam graf (2.4GB) i landmarki (19GB) zajmują ponad 20 GB, nie mówiąc o innych strukturach.
- **Optymalizacja Cache** nadal pozostawia wiele do życzenia. Chociażby można by trzymać graf jako CSR, przekazywać path przez referencję i wiele innych.
- **Statyczny graf**, jeżeli chcielibyśmy wziąć pod uwagę korki, remonty itp. to musielibyśmy za każdym razem puszczać cały preprocessing 
- **Dystans** — algorytmy liczą najkrótszą ścieżkę na bazie dystansu, a nie czasu. 

## Pomysły na dalszy rozwój

- **Wybór landmarków** można poprawić, np. techniką avoid
- **CH** — wprowadzenie Contraction Hierarchies lub innych kolejnych algorytmów
- **Cache refaktor** — tu jeszcze można wiele przyspieszyć
- **narzędzie nawigacyjne**
  - **trasa w przeglądarce**
  - **wybieranie punktów trasy** -- np. klikanie na mapie punktów startu i celu.
- **threads** wprowadzenie multithreadingu
- i wiele innych ;))
