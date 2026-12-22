
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

#include <queue>
#include <limits>
#include <functional>

#include "../comun/Input.h"

using namespace std;

unordered_map<int, vector<int>> cargarGrafo(ifstream& in) {

    unordered_map<int, vector<int>> grafo;

    string linea;

    while (getline(in, linea)) {

        // Buscar el guion que separa el nodo de sus vecinos
        size_t pos = linea.find('-');

        // Obtener el identificador del nodo
        int nodo = stoi(linea.substr(0, pos));

        // Obtener la lista de vecinos
        string listaVecinos = linea.substr(pos + 1);

        stringstream ss(listaVecinos);
        string vecinoTexto;

        while (getline(ss, vecinoTexto, ',')) {

            int vecino = stoi(vecinoTexto);

            // Añadir la conexión en ambos sentidos
            grafo[nodo].push_back(vecino);
            grafo[vecino].push_back(nodo);
        }
    }

    return grafo;
}



unordered_map<int, int> BFS(
    const unordered_map<int, vector<int>>& grafo,
    int origen
) {

    const int INF = numeric_limits<int>::max();

    unordered_map<int, int> dist;

    queue<int> cola;

    // Inicializar todas las distancias
    for (const auto& elemento : grafo) {
        dist[elemento.first] = INF;
    }

    // Distancia del origen
    dist[origen] = 0;
    cola.push(origen);

    while (!cola.empty()) {

        int actual = cola.front();
        cola.pop();

        // Recorrer los vecinos
        for (int vecino : grafo.at(actual)) {

            if (dist[vecino] == INF) {

                dist[vecino] = dist[actual] + 1;

                cola.push(vecino);
            }
        }
    }

    return dist;
}




int buscarCentro(const unordered_map<int, vector<int>>& grafo) {

    int centro = -1;
    int menorMaxima = numeric_limits<int>::max();

    // Probar todos los nodos como origen
    for (const auto& elemento : grafo) {

        int origen = elemento.first;

        // Calcular distancias desde este nodo
        unordered_map<int, int> dist = BFS(grafo, origen);

        int distanciaMaxima = 0;

        // Buscar la distancia más grande
        for (const auto& dato : dist) {

            if (dato.second > distanciaMaxima) {
                distanciaMaxima = dato.second;
            }
        }

        // Comprobar si es el mejor centro
        if (distanciaMaxima < menorMaxima) {

            menorMaxima = distanciaMaxima;
            centro = origen;
        }
    }

    return centro;
}


pair<int, int> buscarCoordenadas(
    const unordered_map<int, vector<int>>& grafo
) {

    // BFS desde las tres esquinas de referencia
    auto d0 = BFS(grafo, 315);
    auto dx = BFS(grafo, 1388);
    auto dy = BFS(grafo, 1346);

    // Coordenadas provisionales del nodo 2026
    int x = (d0[2026] - dx[2026] + 40) / 2;
    int y = (d0[2026] - dy[2026] + 40) / 2;

    // Transformación según las luces 1, 2 y 3
    int X = 60 - y;
    int Y = x + 26;

    return {X, Y};
}



//FUNCION MAIN

int main() {

    ifstream in("input.txt");

    if (!in) {
        cerr << "Error al abrir el fichero." << endl;
        return 1;
    }

    unordered_map<int, vector<int>> grafo = cargarGrafo(in);

    int resultado = buscarCentro(grafo);

    cout << "La luz central es: " << resultado << endl;
    pair<int, int> coordenadas = buscarCoordenadas(grafo);

    cout << "Coordenadas de la luz 2026: ";
    cout << coordenadas.first << ", " << coordenadas.second << endl;

    in.close();

    return 0;
}

