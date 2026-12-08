# PITZ: Shortest-Path Algorithms on a Country-Scale Road Network

*Polish version: [README.pl.md](README.pl.md) · full experiment log (in Polish): [dziennik-prac.md](dziennik-prac.md) · conclusions (in Polish): [koncowe-podsumowanie.md](koncowe-podsumowanie.md)*

A C++ sandbox for implementing and benchmarking point-to-point shortest-path algorithms on the full OpenStreetMap road network of Poland. The program parses OSM data with `libosmium`, builds a road graph (**38.9M vertices**), runs several algorithms between random pairs of points, and can export a route as GeoJSON to display it on a Leaflet map.

Built for the course *Computational Problems in Public Transportation* (Theoretical Computer Science, Jagiellonian University).

## Algorithms

- Dijkstra
- A* (geographic heuristic)
- ALT (A*, Landmarks, Triangle inequality)
- ALT with active landmarks
- Bidirectional ALT
- Bidirectional ALT with active landmarks

## Results

Final benchmark: 1,000 random queries on the full road network of Poland, run on the university server.

| Algorithm                  | Avg time / query | Speedup vs Dijkstra |
|----------------------------|-----------------:|--------------------:|
| Dijkstra                   | 4,829 ms         | 1.00×               |
| A*                         | 1,219 ms         | 3.96×               |
| ALT                        | 395 ms           | 12.22×              |
| ALT (active landmarks)     | 405 ms           | 11.91×              |
| ALT (bidirectional)        | 205 ms           | 23.54×              |
| **ALT (bidir., active)**   | **180 ms**       | **26.80×**          |

32 landmarks: 16 chosen at random and 16 placed by hand along the borders of Poland. This hybrid beat the purely random and purely hand-picked selections.

## Key findings

- **Memory access matters more than the heuristic.** Renumbering vertices along a Morton (Z-order) curve, so that geographically close vertices sit close in memory, plus reusing preallocated search buffers instead of allocating them per query, cut ALT query time **3.6×** in local benchmarks (50 queries).
- **Bidirectional search** gives the expected ~2× speedup over unidirectional ALT.
- **Active landmarks** do not help unidirectional ALT, but speed up bidirectional ALT by about 10%.
- **RAM is the main hardware limit:** the graph takes 2.4 GB and the precomputed landmark distances 19 GB, so preprocessing for the whole country had to run on a university server.

## Limitations and future work

- Graph stored as vectors of edge lists; a CSR layout would further improve cache behavior.
- Static graph with distance-based weights (no travel times or live traffic).
- Better landmark selection (e.g. the *avoid* heuristic), Contraction Hierarchies, multithreading.

## Project structure

```
PITZ/
├── data/            # OSM .pbf maps, serialized binary graph (.graph) and landmarks (.landmarks)
├── include/         # headers: graph structures, builder, serializer, benchmark, algorithms
├── src/             # implementations (dijkstra, a_star, alt, alt_active_ld, alt_bidir, alt_bidir_active, ...)
├── web/             # index.html + route.geojson for displaying a route on a map
├── dziennik-prac.md         # experiment log (Polish)
└── koncowe-podsumowanie.md  # conclusions (Polish)
```

## Build and run

Install [protozero](https://github.com/mapbox/protozero) and [libosmium](https://github.com/osmcode/libosmium) ([manual](https://osmcode.org/libosmium/manual.html)), then download the map of Poland:

```shell
make maps
```

On the first run the `.pbf` file is parsed and ALT preprocessing is performed; later runs load the graph and landmarks from binary files.

```shell
make             # compute a route between two points with all algorithms and export it to GeoJSON
make benchmark   # benchmark on random pairs of points (100 queries by default)
make clean
```

To view the computed route in a browser:

```shell
cd web
python3 -m http.server 8000
open http://localhost:8000
```

## Use of LLMs

LLMs were used for looking up documentation and for mechanical refactoring. Wherever an LLM authored or co-authored a part (e.g. the GeoJSON export, the idea for Morton renumbering), it is noted in the experiment log.
