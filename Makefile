.PHONY: all build run clean maps

all: run

build:
	cmake -DCMAKE_BUILD_TYPE=Release -S . -B build
	$(MAKE) -C build pitz

run: build
	cd build && ./pitz

clean:
	rm -rf build

maps:
	mkdir -p data
	# EUROPA
	# wget -O data/europe.osm.pbf https://download.geofabrik.de/europe-latest.osm.pbf
	
	# POLSKA
	wget -O data/poland.osm.pbf https://download.geofabrik.de/europe/poland-latest.osm.pbf
	
	# MAŁOPOLSKA
	wget -O data/malopolska.osm.pbf https://download.geofabrik.de/europe/poland/malopolskie-latest.osm.pbf

