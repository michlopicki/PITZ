#include "web_tools.hpp"
#include <fstream>
#include <iostream>

// zapisywanie do pliku geojson (by LLM)
void save_to_geojson(const std::vector<Node>& path, const std::string& filename) {
    std::ofstream file(filename);

    // Zapisujemy nagłówek formatu GeoJSON (typ: LineString)
    file << "{\n";
    file << "  \"type\": \"FeatureCollection\",\n";
    file << "  \"features\": [\n";
    file << "    {\n";
    file << "      \"type\": \"Feature\",\n";
    file << "      \"properties\": {},\n";
    file << "      \"geometry\": {\n";
    file << "        \"type\": \"LineString\",\n";
    file << "        \"coordinates\": [\n";

    // Wypisujemy współrzędne (Uwaga: GeoJSON wymaga kolejności [DŁUGOŚĆ, SZEROKOŚĆ] czyli [lon, lat])
    for (size_t i = 0; i < path.size(); ++i) {
        file << "          [" << path[i].lon << ", " << path[i].lat << "]";
        if (i < path.size() - 1) file << ",";
        file << "\n";
    }

    // Zamykamy format
    file << "        ]\n";
    file << "      }\n";
    file << "    }\n";
    file << "  ]\n";
    file << "}\n";

    file.close();
    std::cout << "Trasa zapisana do " << filename << "!\n";
}