#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <stack>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <cmath>

using namespace std;

const int INF = numeric_limits<int>::max() / 2;
const double RADIO_TIERRA_KM = 6371.0;
const double PI = 3.14159265358979323846;

struct Ciudad {
    string nombre;
    string pais;
    double lat;
    double lng;
    long long poblacion;
};

struct Arista {
    int u, v, peso;
    bool operator<(const Arista& otra) const {
        return peso < otra.peso;
    }
};

static double aRadianes(double grados) {
    return grados * PI / 180.0;
}

static int haversineKm(const Ciudad& a, const Ciudad& b) {
    double p1 = aRadianes(a.lat);
    double p2 = aRadianes(b.lat);
    double dp = aRadianes(b.lat - a.lat);
    double dl = aRadianes(b.lng - a.lng);
    double s1 = sin(dp / 2.0);
    double s2 = sin(dl / 2.0);
    double h = s1 * s1 + cos(p1) * cos(p2) * s2 * s2;
    return static_cast<int>(llround(2.0 * RADIO_TIERRA_KM * asin(sqrt(h))));
}

class Grafo {
private:
    vector<Ciudad> ciudades;
    unordered_map<string, int> idCiudad;
    vector<vector<pair<int, int>>> ady;
    vector<Arista> aristas;

    int findSet(int x, vector<int>& padre) {
        if (padre[x] != x)
            padre[x] = findSet(padre[x], padre);
        return padre[x];
    }

    void unionSet(int a, int b, vector<int>& padre, vector<int>& rango) {
        a = findSet(a, padre);
        b = findSet(b, padre);
        if (a != b) {
            if (rango[a] < rango[b]) swap(a, b);
            padre[b] = a;
            if (rango[a] == rango[b]) rango[a]++;
        }
    }

    void agregarAristaNoDirigida(int u, int v, int w) {
        if (u > v) swap(u, v);
        ady[u].push_back({v, w});
        ady[v].push_back({u, w});
        aristas.push_back({u, v, w});
    }

public:
    // Lee CSV con cabecera: ciudad,pais,lat,lng,poblacion
    // y construye aristas conectando cada ciudad con sus k vecinos mas cercanos
    bool cargarDesdeCSV(const string& ruta, int kVecinos) {
        ifstream fin(ruta);
        if (!fin.is_open()) return false;

        ciudades.clear();
        idCiudad.clear();
        ady.clear();
        aristas.clear();

        string linea;
        // Saltar cabecera
        if (!getline(fin, linea)) return false;

        while (getline(fin, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string nombre, pais, latStr, lngStr, pobStr;
            if (!getline(ss, nombre, ',') ||
                !getline(ss, pais, ',') ||
                !getline(ss, latStr, ',') ||
                !getline(ss, lngStr, ',') ||
                !getline(ss, pobStr, ',')) {
                continue;
            }
            Ciudad c{nombre, pais, stod(latStr), stod(lngStr), stoll(pobStr)};
            if (idCiudad.find(c.nombre) == idCiudad.end()) {
                idCiudad[c.nombre] = static_cast<int>(ciudades.size());
                ciudades.push_back(c);
            }
        }
        fin.close();

        int n = static_cast<int>(ciudades.size());
        if (n == 0) return false;
        ady.assign(n, {});

        // Evitar duplicar aristas no dirigidas (u < v)
        vector<vector<bool>> existe(n, vector<bool>(n, false));
        int k = min(kVecinos, max(0, n - 1));

        for (int i = 0; i < n; ++i) {
            vector<pair<int, int>> dists;
            dists.reserve(n - 1);
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                dists.push_back({haversineKm(ciudades[i], ciudades[j]), j});
            }
            partial_sort(dists.begin(), dists.begin() + k, dists.end());

            for (int t = 0; t < k; ++t) {
                int w = dists[t].first;
                int j = dists[t].second;
                int u = min(i, j), v = max(i, j);
                if (!existe[u][v]) {
                    existe[u][v] = true;
                    agregarAristaNoDirigida(u, v, w);
                }
            }
        }
        return true;
    }

    bool existeCiudad(const string& nombre) const {
        return idCiudad.find(nombre) != idCiudad.end();
    }

    void mostrarResumen() const {
        cout << "Vertices: " << ciudades.size()
             << " | Aristas: " << aristas.size() << "\n";
    }

    void exportarCiudades(const string& archivo) const {
        ofstream fout(archivo, ios::app);
        fout << "=== LISTADO DE CIUDADES (" << ciudades.size() << ") ===\n";
        for (size_t i = 0; i < ciudades.size(); ++i) {
            fout << setw(4) << i << ": " << ciudades[i].nombre
                 << " (" << ciudades[i].pais << ", pob: " << ciudades[i].poblacion << ")\n";
        }
        fout << "\n";
        cout << "Listado exportado a '" << archivo << "'.\n";
    }

    void bfs(const string& origenNombre, const string& archivo) const {
        if (!existeCiudad(origenNombre)) {
            cout << "Ciudad no encontrada: " << origenNombre << "\n";
            return;
        }
        int inicio = idCiudad.at(origenNombre);
        vector<bool> visitado(ciudades.size(), false);
        queue<int> q;
        visitado[inicio] = true;
        q.push(inicio);

        ofstream fout(archivo, ios::app);
        fout << "=== BFS desde " << origenNombre << " ===\n";
        int orden = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            fout << (orden++ ? " -> " : "") << ciudades[u].nombre;
            for (const auto& par : ady[u]) {
                if (!visitado[par.first]) {
                    visitado[par.first] = true;
                    q.push(par.first);
                }
            }
        }
        fout << "\n\n";
        cout << "BFS (" << orden << " nodos alcanzados) guardado en '" << archivo << "'.\n";
    }

    void dfs(const string& origenNombre, const string& archivo) const {
        if (!existeCiudad(origenNombre)) {
            cout << "Ciudad no encontrada: " << origenNombre << "\n";
            return;
        }
        int inicio = idCiudad.at(origenNombre);
        vector<bool> visitado(ciudades.size(), false);
        stack<int> st;
        st.push(inicio);

        ofstream fout(archivo, ios::app);
        fout << "=== DFS desde " << origenNombre << " ===\n";
        int orden = 0;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visitado[u]) continue;
            visitado[u] = true;
            fout << (orden++ ? " -> " : "") << ciudades[u].nombre;
            for (auto it = ady[u].rbegin(); it != ady[u].rend(); ++it) {
                if (!visitado[it->first]) st.push(it->first);
            }
        }
        fout << "\n\n";
        cout << "DFS (" << orden << " nodos alcanzados) guardado en '" << archivo << "'.\n";
    }

    void dijkstra(const string& origenNombre, const string& destinoNombre, const string& archivo) const {
        if (!existeCiudad(origenNombre) || !existeCiudad(destinoNombre)) {
            cout << "Una o ambas ciudades no existen.\n";
            return;
        }
        int origen = idCiudad.at(origenNombre);
        int destino = idCiudad.at(destinoNombre);
        int n = static_cast<int>(ciudades.size());

        vector<int> dist(n, INF), padre(n, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[origen] = 0;
        pq.push({0, origen});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (const auto& [v, w] : ady[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    padre[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        ofstream fout(archivo, ios::app);
        fout << "=== Dijkstra: " << origenNombre << " -> " << destinoNombre << " ===\n";
        if (dist[destino] == INF) {
            fout << "No existe camino.\n\n";
            cout << "No hay camino. Registrado en '" << archivo << "'.\n";
            return;
        }

        vector<int> camino;
        for (int curr = destino; curr != -1; curr = padre[curr])
            camino.push_back(curr);
        reverse(camino.begin(), camino.end());

        fout << "Distancia total: " << dist[destino] << " km (" << camino.size() - 1 << " saltos)\n";
        for (size_t i = 0; i < camino.size(); ++i)
            fout << (i ? " -> " : "") << ciudades[camino[i]].nombre;
        fout << "\n\n";

        cout << "Dijkstra: " << dist[destino] << " km (" << camino.size() - 1
             << " saltos). Ruta guardada en '" << archivo << "'.\n";
    }

    void kruskal(const string& archivoTxt, const string& archivoCsv) {
        int n = static_cast<int>(ciudades.size());
        vector<Arista> ordenadas = aristas;
        sort(ordenadas.begin(), ordenadas.end());

        vector<int> padre(n), rango(n, 0);
        for (int i = 0; i < n; ++i) padre[i] = i;

        ofstream fout(archivoTxt, ios::app);
        ofstream fcsv(archivoCsv);
        fcsv << "origen,destino,peso_km\n";

        fout << "=== MST - Algoritmo de Kruskal ===\n";
        long long costoTotal = 0;
        int elegidas = 0;
        for (const auto& a : ordenadas) {
            if (findSet(a.u, padre) != findSet(a.v, padre)) {
                unionSet(a.u, a.v, padre, rango);
                fout << "  " << left << setw(20) << ciudades[a.u].nombre
                     << " -- " << left << setw(20) << ciudades[a.v].nombre
                     << " : " << a.peso << " km\n";
                fcsv << ciudades[a.u].nombre << "," << ciudades[a.v].nombre << "," << a.peso << "\n";
                costoTotal += a.peso;
                elegidas++;
            }
        }
        fout << "Aristas en el MST: " << elegidas << " | Longitud total: " << costoTotal << " km\n\n";
        cout << "Kruskal: " << elegidas << " aristas, " << costoTotal
             << " km totales. Guardado en '" << archivoTxt << "' y '" << archivoCsv << "'.\n";
    }
};

int main() {
    const string salidaTxt = "output.txt";
    const string salidaCsv = "mst_output.csv";

    ofstream limpiar(salidaTxt, ios::trunc);
    limpiar.close();

    cout << "=== Actividad Tema 4 - AED1: Red de Ciudades UE ===\n";
    cout << "Selecciona dataset:\n"
         << "1. ue_27_capitales.csv\n"
         << "2. ue_top_100.csv\n"
         << "3. ue_top_500.csv\n"
         << "4. ue_top_1000.csv\n"
         << "Opcion: ";
    int ds;
    cin >> ds;

    string archivo;
    switch (ds) {
        case 1: archivo = "dataset/geoname/ue_27_capitales.csv"; break;
        case 2: archivo = "dataset/geoname/ue_top_100.csv"; break;
        case 3: archivo = "dataset/geoname/ue_top_500.csv"; break;
        case 4: archivo = "dataset/geoname/ue_top_1000.csv"; break;
        default: cout << "Opcion invalida.\n"; return 1;
    }

    int kVecinos;
    cout << "Numero de vecinos mas cercanos por ciudad (ej. 5): ";
    cin >> kVecinos;

    Grafo g;
    if (!g.cargarDesdeCSV(archivo, kVecinos)) {
        cerr << "Error: no se pudo abrir '" << archivo << "'.\n";
        return 1;
    }

    g.mostrarResumen();

    int opcion;
    do {
        cout << "\n1. Exportar ciudades  2. BFS  3. DFS  4. Dijkstra  5. Kruskal  0. Salir\nOpcion: ";
        if (!(cin >> opcion)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (opcion == 1) {
            g.exportarCiudades(salidaTxt);
        } else if (opcion == 2) {
            string origen;
            cout << "Origen: ";
            getline(cin, origen);
            g.bfs(origen, salidaTxt);
        } else if (opcion == 3) {
            string origen;
            cout << "Origen: ";
            getline(cin, origen);
            g.dfs(origen, salidaTxt);
        } else if (opcion == 4) {
            string origen, destino;
            cout << "Origen: ";
            getline(cin, origen);
            cout << "Destino: ";
            getline(cin, destino);
            g.dijkstra(origen, destino, salidaTxt);
        } else if (opcion == 5) {
            g.kruskal(salidaTxt, salidaCsv);
        }
    } while (opcion != 0);

    return 0;
}