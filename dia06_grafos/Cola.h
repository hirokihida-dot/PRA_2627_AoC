#ifndef COLA_H
#define COLA_H

#include <stdexcept>

// Cola FIFO implementada con una lista simplemente enlazada.
// Se inserta por el final y se extrae por el principio, ambas en O(1).
template <typename T>
class Cola {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;

        Nodo(const T& d) : dato(d), siguiente(nullptr) {}
    };

    Nodo* primero;   // Elemento que sale antes
    Nodo* ultimo;    // Elemento insertado mas recientemente
    int numElementos;

public:
    Cola() : primero(nullptr), ultimo(nullptr), numElementos(0) {}

    ~Cola() {
        while (!vacia()) {
            desencolar();
        }
    }

    // La cola gestiona memoria dinamica: se prohibe copiarla
    // para evitar que dos objetos liberen los mismos nodos.
    Cola(const Cola&) = delete;
    Cola& operator=(const Cola&) = delete;

    // Inserta un elemento al final de la cola
    void encolar(const T& dato) {
        Nodo* nuevo = new Nodo(dato);

        if (vacia()) {
            primero = nuevo;
        } else {
            ultimo->siguiente = nuevo;
        }

        ultimo = nuevo;
        numElementos++;
    }

    // Elimina el elemento del principio de la cola
    void desencolar() {
        if (vacia()) {
            throw std::out_of_range("desencolar: la cola esta vacia");
        }

        Nodo* aux = primero;
        primero = primero->siguiente;

        if (primero == nullptr) {
            ultimo = nullptr;
        }

        delete aux;
        numElementos--;
    }

    // Devuelve el elemento del principio sin eliminarlo
    const T& frente() const {
        if (vacia()) {
            throw std::out_of_range("frente: la cola esta vacia");
        }
        return primero->dato;
    }

    bool vacia() const {
        return primero == nullptr;
    }

    int tamano() const {
        return numElementos;
    }
};

#endif
