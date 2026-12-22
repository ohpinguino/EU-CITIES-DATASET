#include "Grafo.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <stack>

namespace {
constexpr int INF = std::numeric_limits<int>::max() / 2;
constexpr double RADIO_TIERRA_KM = 6371.0;
constexpr double PI = 3.14159265358979323846;
}

double Grafo::aRadianes(double grados) {
    return grados * PI / 180.0;
}

int Grafo::haversineKm(const Ciudad& a, const Ciudad& b) {
    double p1 = aRadianes(a.lat);
    double p2 = aRadianes(b.lat);
    double dp = aRadianes(b.lat - a.lat);
    double dl = aRadianes(b.lng - a.lng);
    double s1 = std::sin(dp / 2.0);
    double s2 = std::sin(dl / 2.0);
    double h = s1 * s1 + std::cos(p1) * std::cos(p2) * s2 * s2;
    return static_cast<int>(std::llround(2.0 * RADIO_TIERRA_KM * std::asin(std::sqrt(h))));
}

int Grafo::findSet(int x, std::vector<int>& padre) const {
    if (padre[x] != x) {
        padre[x] = findSet(padre[x], padre);
    }
    return padre[x];
}

void Grafo::unionSet(int a, int b, std::vector<int>& padre, std::vector<int>& rango) const {
    a = findSet(a, padre);
    b = findSet(b, padre);
    if (a != b) {
        if (rango[a] < rango[b]) {
            std::swap(a, b);
        }
        padre[b] = a;
        if (rango[a] == rango[b]) {
            rango[a]++;
        }
    }
}

void Grafo::agregarAristaNoDirigida(int u, int v, int w) {
    if (u > v) {
        std::swap(u, v);
    }
    ady[u].push_back({v, w});
    ady[v].push_back({u, w});
    aristas.push_back({u, v, w});
}

bool Grafo::cargarDesdeCSV(const std::string& ruta, int kVecinos) {
    std::ifstream fin(ruta);
    if (!fin.is_open()) {
        return false;
    }

    ciudades.clear();
    idCiudad.clear();
    ady.clear();
    aristas.clear();

    std::string linea;
    if (!std::getline(fin, linea)) {
        return false;
    }

    while (std::getline(fin, linea)) {
        if (linea.empty()) {
            continue;
        }
        std::stringstream ss(linea);
        std::string nombre, pais, latStr, lngStr, pobStr;
        if (!std::getline(ss, nombre, ',') ||
            !std::getline(ss, pais, ',') ||
            !std::getline(ss, latStr, ',') ||
            !std::getline(ss, lngStr, ',') ||
            !std::getline(ss, pobStr, ',')) {
            continue;
        }
        Ciudad c{nombre, pais, std::stod(latStr), std::stod(lngStr), std::stoll(pobStr)};
        if (idCiudad.find(c.nombre) == idCiudad.end()) {
            idCiudad[c.nombre] = static_cast<int>(ciudades.size());
            ciudades.push_back(c);
        }
    }
    fin.close();

    int n = static_cast<int>(ciudades.size());
    if (n == 0) {
        return false;
    }
    ady.assign(n, {});

    std::vector<std::vector<bool>> existe(n, std::vector<bool>(n, false));
    int k = std::min(kVecinos, std::max(0, n - 1));

    for (int i = 0; i < n; ++i) {
        std::vector<std::pair<int, int>> dists;
        dists.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                continue;
            }
            dists.push_back({haversineKm(ciudades[i], ciudades[j]), j});
        }
        std::partial_sort(dists.begin(), dists.begin() + k, dists.end());

        for (int t = 0; t < k; ++t) {
            int w = dists[t].first;
            int j = dists[t].second;
            int u = std::min(i, j);
            int v = std::max(i, j);
            if (!existe[u][v]) {
                existe[u][v] = true;
                agregarAristaNoDirigida(u, v, w);
            }
        }
    }
    return true;
}

bool Grafo::existeCiudad(const std::string& nombre) const {
    return idCiudad.find(nombre) != idCiudad.end();
}

void Grafo::mostrarResumen() const {
    std::cout << "Vertices: " << ciudades.size()
              << " | Aristas: " << aristas.size() << "
";
}

void Grafo::exportarCiudades(const std::string& archivo) const {
    std::ofstream fout(archivo, std::ios::app);
    fout << "=== LISTADO DE CIUDADES (" << ciudades.size() << ") ===
";
    for (size_t i = 0; i < ciudades.size(); ++i) {
        fout << std::setw(4) << i << ": " << ciudades[i].nombre
             << " (" << ciudades[i].pais << ", pob: " << ciudades[i].poblacion << ")
";
    }
    fout << "
";
    std::cout << "Listado exportado a '" << archivo << "'.
";
}

void Grafo::bfs(const std::string& origenNombre, const std::string& archivo) const {
    if (!existeCiudad(origenNombre)) {
        std::cout << "Ciudad no encontrada: " << origenNombre << "
";
        return;
    }
    int inicio = idCiudad.at(origenNombre);
    std::vector<bool> visitado(ciudades.size(), false);
    std::queue<int> q;
    visitado[inicio] = true;
    q.push(inicio);

    std::ofstream fout(archivo, std::ios::app);
    fout << "=== BFS desde " << origenNombre << " ===
";
    int orden = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        fout << (orden++ ? " -> " : "") << ciudades[u].nombre;
        for (const auto& par : ady[u]) {
            if (!visitado[par.first]) {
                visitado[par.first] = true;
                q.push(par.first);
            }
        }
    }
    fout << "

";
    std::cout << "BFS (" << orden << " nodos alcanzados) guardado en '" << archivo << "'.
";
}

void Grafo::dfs(const std::string& origenNombre, const std::string& archivo) const {
    if (!existeCiudad(origenNombre)) {
        std::cout << "Ciudad no encontrada: " << origenNombre << "
";
        return;
    }
    int inicio = idCiudad.at(origenNombre);
    std::vector<bool> visitado(ciudades.size(), false);
    std::stack<int> st;
    st.push(inicio);

    std::ofstream fout(archivo, std::ios::app);
    fout << "=== DFS desde " << origenNombre << " ===
";
    int orden = 0;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        if (visitado[u]) {
            continue;
        }
        visitado[u] = true;
        fout << (orden++ ? " -> " : "") << ciudades[u].nombre;
        for (auto it = ady[u].rbegin(); it != ady[u].rend(); ++it) {
            if (!visitado[it->first]) {
                st.push(it->first);
            }
        }
    }
    fout << "

";
    std::cout << "DFS (" << orden << " nodos alcanzados) guardado en '" << archivo << "'.
";
}

void Grafo::dijkstra(const std::string& origenNombre, const std::string& destinoNombre, const std::string& archivo) const {
    if (!existeCiudad(origenNombre) || !existeCiudad(destinoNombre)) {
        std::cout << "Una o ambas ciudades no existen.
";
        return;
    }
    int origen = idCiudad.at(origenNombre);
    int destino = idCiudad.at(destinoNombre);
    int n = static_cast<int>(ciudades.size());

    std::vector<int> dist(n, INF), padre(n, -1);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    dist[origen] = 0;
    pq.push({0, origen});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) {
            continue;
        }
        for (const auto& [v, w] : ady[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                padre[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    std::ofstream fout(archivo, std::ios::app);
    fout << "=== Dijkstra: " << origenNombre << " -> " << destinoNombre << " ===
";
    if (dist[destino] == INF) {
        fout << "No existe camino.

";
        std::cout << "No hay camino. Registrado en '" << archivo << "'.
";
        return;
    }

    std::vector<int> camino;
    for (int curr = destino; curr != -1; curr = padre[curr]) {
        camino.push_back(curr);
    }
    std::reverse(camino.begin(), camino.end());

    fout << "Distancia total: " << dist[destino] << " km (" << camino.size() - 1 << " saltos)
";
    for (size_t i = 0; i < camino.size(); ++i) {
        fout << (i ? " -> " : "") << ciudades[camino[i]].nombre;
    }
    fout << "

";

    std::cout << "Dijkstra: " << dist[destino] << " km (" << camino.size() - 1
              << " saltos). Ruta guardada en '" << archivo << "'.
";
}

void Grafo::kruskal(const std::string& archivoTxt, const std::string& archivoCsv) const {
    int n = static_cast<int>(ciudades.size());
    std::vector<Arista> ordenadas = aristas;
    std::sort(ordenadas.begin(), ordenadas.end());

    std::vector<int> padre(n), rango(n, 0);
    for (int i = 0; i < n; ++i) {
        padre[i] = i;
    }

    std::ofstream fout(archivoTxt, std::ios::app);
    std::ofstream fcsv(archivoCsv);
    fcsv << "origen,destino,peso_km
";

    fout << "=== MST - Algoritmo de Kruskal ===
";
    long long costoTotal = 0;
    int elegidas = 0;
    for (const auto& a : ordenadas) {
        if (findSet(a.u, padre) != findSet(a.v, padre)) {
            unionSet(a.u, a.v, padre, rango);
            fout << "  " << std::left << std::setw(20) << ciudades[a.u].nombre
                 << " -- " << std::left << std::setw(20) << ciudades[a.v].nombre
                 << " : " << a.peso << " km
";
            fcsv << ciudades[a.u].nombre << "," << ciudades[a.v].nombre << "," << a.peso << "
";
            costoTotal += a.peso;
            elegidas++;
        }
    }
    fout << "Aristas en el MST: " << elegidas << " | Longitud total: " << costoTotal << " km

";
    std::cout << "Kruskal: " << elegidas << " aristas, " << costoTotal
              << " km totales. Guardado en '" << archivoTxt << "' y '" << archivoCsv << "'.
";
}
