#ifndef GRAFO_H
#define GRAFO_H

#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "../comun/HashTable.h"
#include "../comun/ListLinked.h"
#include "Cola.h"

// Grafo no dirigido representado como lista de adyacencia:
//  - adyacencia: tabla hash  id del nodo (como string) -> lista enlazada de vecinos
//  - listaNodos: lista con los ids de todos los nodos, para poder recorrerlos
class Grafo {
private:
    HashTable<ListLinked<int>> adyacencia;
    ListLinked<int> listaNodos;
    int contadorNodos;

    static std::string clave(int nodo) {
        return std::to_string(nodo);
    }

    // Devuelve la lista de vecinos del nodo, creandolo si todavia no existe
    ListLinked<int>& obtenerOCrear(int nodo) {
        std::string k = clave(nodo);
        if (!adyacencia.contains(k)) {
            adyacencia.insert(k, ListLinked<int>());
            listaNodos.append(nodo);
            contadorNodos++;
        }
        return adyacencia.at(k);
    }

public:
    // capacidad: numero de cubos de la tabla hash (mejor un primo)
    explicit Grafo(int capacidad = 4099) : adyacencia(capacidad), contadorNodos(0) {}

    // Añade una arista no dirigida entre a y b (sin duplicarla si ya existe)
    void anadirArista(int a, int b) {
        ListLinked<int>& vecinosA = obtenerOCrear(a);
        if (vecinosA.search(b) != -1) {
            return;
        }
        vecinosA.append(b);
        obtenerOCrear(b).append(a);
    }

    // Lee el grafo del fichero. Cada linea tiene el formato "nodo-v1,v2,v3"
    void cargar(std::ifstream& in) {

        std::string linea;

        while (std::getline(in, linea)) {

            // Quitar el '\r' de los ficheros con saltos de linea de Windows
            if (!linea.empty() && linea.back() == '\r') {
                linea.pop_back();
            }

            // Ignorar lineas vacias (por ejemplo, al final del fichero)
            if (linea.empty()) {
                continue;
            }

            // Buscar el guion que separa el nodo de sus vecinos
            size_t pos = linea.find('-');

            // Obtener el identificador del nodo
            int nodo = std::stoi(linea.substr(0, pos));

            // Obtener la lista de vecinos
            std::stringstream ss(linea.substr(pos + 1));
            std::string vecinoTexto;

            while (std::getline(ss, vecinoTexto, ',')) {
                anadirArista(nodo, std::stoi(vecinoTexto));
            }
        }
    }

    const ListLinked<int>& vecinos(int nodo) const {
        return adyacencia.at(clave(nodo));
    }

    // Numero de vecinos del nodo
    int grado(int nodo) const {
        int total = 0;
        for (int vecino : vecinos(nodo)) {
            (void)vecino;
            total++;
        }
        return total;
    }

    const ListLinked<int>& nodos() const {
        return listaNodos;
    }

    int numNodos() const {
        return contadorNodos;
    }
};


// Recorrido en anchura desde origen. Rellena dist (debe llegar vacia) con la
// distancia minima a cada nodo; los nodos inalcanzables quedan con INF.
// dist se recibe por referencia porque HashTable no se puede copiar.
inline void BFS(const Grafo& grafo, int origen, HashTable<int>& dist) {

    const int INF = std::numeric_limits<int>::max();

    Cola<int> cola;

    // Inicializar todas las distancias
    for (int nodo : grafo.nodos()) {
        dist.insert(std::to_string(nodo), INF);
    }

    // Distancia del origen
    dist.at(std::to_string(origen)) = 0;
    cola.encolar(origen);

    while (!cola.vacia()) {

        int actual = cola.frente();
        cola.desencolar();

        int distActual = dist.at(std::to_string(actual));

        // Recorrer los vecinos
        for (int vecino : grafo.vecinos(actual)) {

            int& distVecino = dist.at(std::to_string(vecino));

            if (distVecino == INF) {

                distVecino = distActual + 1;

                cola.encolar(vecino);
            }
        }
    }
}


// Capacidad de la tabla de distancias: el doble de nodos para pocas colisiones
inline int capacidadDistancias(const Grafo& grafo) {
    return 2 * grafo.numNodos() + 1;
}


// Devuelve el nodo cuya distancia maxima al resto es la menor
inline int buscarCentro(const Grafo& grafo) {

    int centro = -1;
    int menorMaxima = std::numeric_limits<int>::max();

    // Probar todos los nodos como origen
    for (int origen : grafo.nodos()) {

        // Calcular distancias desde este nodo
        HashTable<int> dist(capacidadDistancias(grafo));
        BFS(grafo, origen, dist);

        int distanciaMaxima = 0;

        // Buscar la distancia más grande
        for (int nodo : grafo.nodos()) {

            int d = dist.at(std::to_string(nodo));

            if (d > distanciaMaxima) {
                distanciaMaxima = d;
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


// Luz cuya posicion final se conoce (dato del enunciado)
struct Referencia {
    int id;
    int x;
    int y;
};


// Coloca la cuadricula usando las tres referencias y devuelve las
// coordenadas finales del nodo objetivo.
//  1. Las esquinas son los nodos con 2 vecinos. Se toma una como origen (0,0)
//     y las dos mas cercanas a ella como extremos de los ejes X e Y.
//  2. En una cuadricula la distancia BFS es la distancia Manhattan, asi que
//     con tres BFS se obtienen las coordenadas locales de cualquier nodo:
//        d0 = x + y,  dx = (L - x) + y,  dy = x + (L - y)
//     =>  x = (d0 - dx + L) / 2,  y = (d0 - dy + L) / 2
//  3. Se prueban las 8 simetrias del cuadrado (rotaciones y volteos) mas una
//     traslacion, y se elige la que lleva las tres referencias a su sitio.
// Lanza std::runtime_error si el grafo no es una cuadricula o si ninguna
// orientacion encaja con las referencias.
inline std::pair<int, int> buscarCoordenadas(
    const Grafo& grafo,
    int objetivo,
    const Referencia refs[3]
) {

    // 1. Buscar las cuatro esquinas
    int esquinas[4];
    int numEsquinas = 0;

    for (int nodo : grafo.nodos()) {
        if (grafo.grado(nodo) == 2) {
            if (numEsquinas == 4) {
                throw std::runtime_error("El grafo tiene mas de 4 esquinas: no es una cuadricula");
            }
            esquinas[numEsquinas++] = nodo;
        }
    }

    if (numEsquinas != 4) {
        throw std::runtime_error("El grafo no tiene 4 esquinas: no es una cuadricula");
    }

    const int cap = capacidadDistancias(grafo);

    int origen = esquinas[0];
    HashTable<int> d0(cap);
    BFS(grafo, origen, d0);

    // De las otras tres esquinas, las dos mas cercanas al origen son los
    // extremos de los ejes; la mas lejana es la opuesta
    int ejeX = -1, ejeY = -1, opuesta = -1;

    for (int i = 1; i < 4; i++) {
        int e = esquinas[i];
        if (opuesta == -1 ||
            d0.at(std::to_string(e)) > d0.at(std::to_string(opuesta))) {
            opuesta = e;
        }
    }

    for (int i = 1; i < 4; i++) {
        int e = esquinas[i];
        if (e == opuesta) continue;
        if (ejeX == -1) ejeX = e; else ejeY = e;
    }

    const int L = d0.at(std::to_string(ejeX));   // lado de la cuadricula

    HashTable<int> dx(cap), dy(cap);
    BFS(grafo, ejeX, dx);
    BFS(grafo, ejeY, dy);

    // 2. Coordenadas locales de un nodo
    auto local = [&](int nodo) {
        std::string k = std::to_string(nodo);
        int x = (d0.at(k) - dx.at(k) + L) / 2;
        int y = (d0.at(k) - dy.at(k) + L) / 2;
        return std::make_pair(x, y);
    };

    // 3. Las 8 simetrias del cuadrado como matrices {a, b, c, d}:
    //    x' = a*x + b*y,  y' = c*x + d*y
    const int simetrias[8][4] = {
        { 1,  0,  0,  1}, { 0, -1,  1,  0}, {-1,  0,  0, -1}, { 0,  1, -1,  0},
        {-1,  0,  0,  1}, { 1,  0,  0, -1}, { 0,  1,  1,  0}, { 0, -1, -1,  0}
    };

    std::pair<int, int> locRefs[3];
    for (int i = 0; i < 3; i++) {
        locRefs[i] = local(refs[i].id);
    }

    for (const auto& m : simetrias) {

        auto aplicar = [&](std::pair<int, int> p) {
            return std::make_pair(m[0] * p.first + m[1] * p.second,
                                  m[2] * p.first + m[3] * p.second);
        };

        // La traslacion se deduce de la primera referencia
        std::pair<int, int> r0 = aplicar(locRefs[0]);
        int tx = refs[0].x - r0.first;
        int ty = refs[0].y - r0.second;

        // Comprobar que las tres referencias caen en su sitio
        bool encaja = true;
        for (int i = 0; i < 3 && encaja; i++) {
            std::pair<int, int> r = aplicar(locRefs[i]);
            encaja = (r.first + tx == refs[i].x && r.second + ty == refs[i].y);
        }

        if (encaja) {
            std::pair<int, int> r = aplicar(local(objetivo));
            return {r.first + tx, r.second + ty};
        }
    }

    throw std::runtime_error("Ninguna orientacion coloca las referencias en su sitio");
}

#endif
