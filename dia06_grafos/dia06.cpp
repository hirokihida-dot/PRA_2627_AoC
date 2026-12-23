
#include <iostream>
#include <fstream>
#include <utility>

#include "../comun/Input.h"
#include "Grafo.h"

using namespace std;


//FUNCION MAIN

int main() {

    ifstream in("input.txt");

    if (!in) {
        cerr << "Error al abrir el fichero." << endl;
        return 1;
    }

    Grafo grafo;
    grafo.cargar(in);

    int resultado = buscarCentro(grafo);

    cout << "La luz central es: " << resultado << endl;

    // Posiciones de las luces 1, 2 y 3 indicadas en el enunciado
    const Referencia refs[3] = {
        {1, 47, 30},
        {2, 29, 59},
        {3, 56, 35}
    };

    pair<int, int> coordenadas = buscarCoordenadas(grafo, 2026, refs);

    cout << "Coordenadas de la luz 2026: ";
    cout << coordenadas.first << ", " << coordenadas.second << endl;

    in.close();

    return 0;
}
