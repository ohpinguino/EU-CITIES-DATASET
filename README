# EU Cities Dataset & Graph Analysis (AED1 - Tema 4)

Proyecto en C++ y Python para el análisis de redes de ciudades europeas mediante algoritmos de grafos (**BFS, DFS, Dijkstra y Kruskal**).

## Separación de responsabilidades
* **Python (`scripts/`):** exclusivamente para preprocesamiento, filtrado y limpieza de los datasets fuente.
* **C++ (`src/`):** carga de nodos, cálculo de distancias ortodrómicas (fórmula de Haversine), construcción del grafo ($k$ vecinos más cercanos) y ejecución de algoritmos.

## Estructura del repositorio
```text
.
├── dataset/
│   ├── raw/                  # Fuentes originales (worldcities.csv, cities15000.txt)
│   ├── geoname/              # CSVs procesados desde GeoNames (Europa)
│   └── simplemaps/           # CSVs procesados desde SimpleMaps (UE-27)
├── scripts/
│   ├── generar_datasets_ue.py
│   └── generar_datasets_europa_geonames.py
├── src/
│   └── grafos_aed.cpp
└── README.md
```

## Especificaciones de los datasets
Todos los CSV procesados comparten el mismo formato limpio con cabecera:
```csv
ciudad,pais,lat,lng,poblacion
```
Se generan **4 tamaños** por fuente:
* **Capitales:** 1 capital principal por país.
* **Top 100 / Top 500 / Top 1000:** ciudades ordenadas por población descendente.

> **Nota sobre fuentes:** `GeoNames (cities15000.txt)` usa poblaciones municipales reales. `SimpleMaps (worldcities.csv)` incluye datos metropolitanos en algunos municipios (ej. conurbación de Silesia/Katowice en Polonia), por lo que su script aplica una deduplicación geográfica en un radio de 25 km.

## Uso

### 1. Preprocesamiento (Python)
Desde la raíz del proyecto (requiere únicamente la biblioteca estándar de Python):
```bash
python3 scripts/generar_datasets_europa_geonames.py
python3 scripts/generar_datasets_ue.py
```

### 2. Compilación y ejecución (C++)
```bash
g++ -std=c++17 -O2 -Wall src/grafos_aed.cpp -o grafos_aed
./grafos_aed
```

Al ejecutar el programa:
1. Selecciona el dataset (`1`–`4`).
2. Indica el número de vecinos más cercanos ($k$, p. ej. `5`) para construir un grafo disperso.
3. Usa el menú para exportar el listado de ciudades, ejecutar **BFS**, **DFS**, **Dijkstra** (introduciendo el nombre exacto de la ciudad) o **Kruskal**.

## Archivos de salida
* `output.txt`: acumula los resultados legibles de la sesión (se limpia al iniciar una nueva ejecución).
* `mst_output.csv`: exporta el Árbol de Expansión Mínima (Kruskal) en formato `origen,destino,peso_km`.