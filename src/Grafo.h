#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Ciudad {
    std::string nombre;
    std::string pais;
    double lat;
    double lng;
    long long poblacion;
};

struct Arista {
    int u;
    int v;
    int peso;
    bool operator<(const Arista& otra) const {
        return peso < otra.peso;
    }
};

class Grafo {
private:
    std::vector<Ciudad> ciudades;
    std::unordered_map<std::string, int> idCiudad;
    std::vector<std::vector<std::pair<int, int>>> ady;
    std::vector<Arista> aristas;

    static double aRadianes(double grados);
    static int haversineKm(const Ciudad& a, const Ciudad& b);

    int findSet(int x, std::vector<int>& padre) const;
    void unionSet(int a, int b, std::vector<int>& padre, std::vector<int>& rango) const;
    void agregarAristaNoDirigida(int u, int v, int w);

public:
    bool cargarDesdeCSV(const std::string& ruta, int kVecinos);
    bool existeCiudad(const std::string& nombre) const;
    void mostrarResumen() const;

    void exportarCiudades(const std::string& archivo) const;
    void bfs(const std::string& origenNombre, const std::string& archivo) const;
    void dfs(const std::string& origenNombre, const std::string& archivo) const;
    void dijkstra(const std::string& origenNombre, const std::string& destinoNombre, const std::string& archivo) const;
    void kruskal(const std::string& archivoTxt, const std::string& archivoCsv) const;
};

#endif // GRAFO_HPP
