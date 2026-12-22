#include "Grafo.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <string>

int main() {
    const std::string salidaTxt = "output.txt";
    const std::string salidaCsv = "mst_output.csv";

    std::ofstream limpiar(salidaTxt, std::ios::trunc);
    limpiar.close();

    std::cout << "=== Actividad Tema 4 - AED1: Red de Ciudades UE ===
";
    std::cout << "Selecciona dataset:
"
              << "1. ue_27_capitales.csv
"
              << "2. ue_top_100.csv
"
              << "3. ue_top_500.csv
"
              << "4. ue_top_1000.csv
"
              << "Opcion: ";
    int ds;
    if (!(std::cin >> ds)) {
        return 1;
    }

    std::string archivo;
    switch (ds) {
        case 1: archivo = "dataset/geoname/ue_27_capitales.csv"; break;
        case 2: archivo = "dataset/geoname/ue_top_100.csv"; break;
        case 3: archivo = "dataset/geoname/ue_top_500.csv"; break;
        case 4: archivo = "dataset/geoname/ue_top_1000.csv"; break;
        default: std::cout << "Opcion invalida.
"; return 1;
    }

    int kVecinos;
    std::cout << "Numero de vecinos mas cercanos por ciudad (ej. 5): ";
    std::cin >> kVecinos;

    Grafo g;
    if (!g.cargarDesdeCSV(archivo, kVecinos)) {
        std::cerr << "Error: no se pudo abrir '" << archivo << "'.
";
        return 1;
    }

    g.mostrarResumen();

    int opcion;
    do {
        std::cout << "
1. Exportar ciudades  2. BFS  3. DFS  4. Dijkstra  5. Kruskal  0. Salir
Opcion: ";
        if (!(std::cin >> opcion)) {
            break;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '
');

        if (opcion == 1) {
            g.exportarCiudades(salidaTxt);
        } else if (opcion == 2) {
            std::string origen;
            std::cout << "Origen: ";
            std::getline(std::cin, origen);
            g.bfs(origen, salidaTxt);
        } else if (opcion == 3) {
            std::string origen;
            std::cout << "Origen: ";
            std::getline(std::cin, origen);
            g.dfs(origen, salidaTxt);
        } else if (opcion == 4) {
            std::string origen, destino;
            std::cout << "Origen: ";
            std::getline(std::cin, origen);
            std::cout << "Destino: ";
            std::getline(std::cin, destino);
            g.dijkstra(origen, destino, salidaTxt);
        } else if (opcion == 5) {
            g.kruskal(salidaTxt, salidaCsv);
        }
    } while (opcion != 0);

    return 0;
}
