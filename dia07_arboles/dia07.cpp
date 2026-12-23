#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include "../comun/BSTreeDict.h"
#include "../comun/Input.h"
#include "SistemaLineal.h"

using namespace std;

struct Punto {
    double x;
    double y;
};

struct InfoNodo {
    string nombre;
    string tipo; //tipos: at, from o between
    Punto coordenadas;
};

Punto poner_coord(const string &texto){
    int coma = texto.find(','); //busca donde esta la coma
    
    //extraer las coordenadas del texto
    string parte_x = texto.substr(0, coma);
    string parte_y = texto.substr(coma + 1);

    //convertir cada string a int con sus respectivas x e y
    double coord_x = stod(parte_x);
    double coord_y = stod(parte_y);

    return{coord_x, coord_y};
}

Punto calcular_coord_hijo(const string &texto, const Punto &coord_padre){
    int coma = texto.find(','); //busca donde esta la coma
    
    //extraer las coordenadas del texto
    string parte_x = texto.substr(0, coma);
    string parte_y = texto.substr(coma+1);

    //convertir cada string a int con sus respectivas x e y, y sumarle las coordenadas del padre
    double coord_x = stod(parte_x)+coord_padre.x;
    double coord_y = stod(parte_y)+coord_padre.y;

    return{coord_x, coord_y};
}

Punto calcular_coord_padre(const string &texto, const Punto &coord_hijo){ //si tengo la linea es A form B y tengo A y no B, calcula B
    int coma = texto.find(',');
    double dx = stod(texto.substr(0, coma));
    double dy = stod(texto.substr(coma + 1));

    return {coord_hijo.x - dx, coord_hijo.y - dy};
}

Punto calcular_coord_between(const Punto &coord_hijo1, const Punto &coord_hijo2){
    //calcular coordenadas del padre haaciendo la media de los hijos
    double coord_x = (coord_hijo1.x + coord_hijo2.x)/2.0;
    double coord_y = (coord_hijo1.y + coord_hijo2.y)/2.0;

    return{coord_x, coord_y};
}

Punto calcular_coord_extremo(const Punto &coord_medio, const Punto &coord_otro){ //coordenadas de un extremo en caso de tener la de between y otro extremo
    return {2.0 * coord_medio.x - coord_otro.x, 2.0 * coord_medio.y - coord_otro.y};
}

//parte 2: plantea todas las instrucciones como un sistema de ecuaciones y lo
//resuelve a la vez. Hace falta porque hay puntos (como X) que no se pueden
//despejar de uno en uno: todas las lineas que los mencionan tienen 2 o mas incognitas
void resolver_parte2(const vector<string> &lineas, const string &objetivo){
    SistemaLineal sistema;

    for (const string &linea : lineas) {
        istringstream iss(linea);
        string nombre, is_kw, tercera;
        if (!(iss >> nombre >> is_kw >> tercera)) {
            continue; //linea vacia
        }

        if (tercera == "at") {
            string coords;
            iss >> coords;
            int coma = coords.find(',');
            sistema.anadirFijo(nombre, stoll(coords.substr(0, coma)), stoll(coords.substr(coma + 1)));
        }
        else if (tercera == "between") {
            string hijo1, and_kw, hijo2;
            iss >> hijo1 >> and_kw >> hijo2;
            sistema.anadirPuntoMedio(nombre, hijo1, hijo2);
        }
        else {
            string from_kw, padre;
            iss >> from_kw >> padre;
            int coma = tercera.find(',');
            sistema.anadirDesplazamiento(nombre, padre, stoll(tercera.substr(0, coma)), stoll(tercera.substr(coma + 1)));
        }
    }

    Fraccion x, y;
    if (sistema.posicion(objetivo, x, y)) {
        cout << "Parte 2 (" << objetivo << "): " << x << "," << y << endl;
    } else {
        cout << "Parte 2: la posicion de " << objetivo << " no esta determinada" << endl;
    }
}

//guarda todos los nodos creados con new y los libera al destruirse.
//el diccionario solo guarda punteros, asi que al destruirlo los nodos no se liberan.
//no se pueden liberar recorriendo left/right porque un mismo nodo puede ser
//hijo de varios y se borraria dos veces. Al ser un objeto local, su destructor
//se ejecuta en cualquier salida de main (return o excepcion)
struct RegistroNodos {
    vector<BSNode<InfoNodo>*> nodos;

    ~RegistroNodos() {
        for (BSNode<InfoNodo>* nodo : nodos) {
            delete nodo;
        }
    }
};

BSNode<InfoNodo>* buscar_o_null(BSTreeDict<BSNode<InfoNodo>*> &dict, const string &clave){ //para que no se rompa el programa si no encuentra la clave, devuelve nullptr
    try {
        return dict.search(clave);
    } catch (const std::runtime_error &) {
        return nullptr;
    }
}

int main() {
    ifstream in("input.txt");

    if (!in) {
        cerr << "Error al abrir el fichero." << endl;
        return 1;
    }
    
    BSTreeDict<BSNode<InfoNodo>*> dict;
    RegistroNodos registro; //se encarga de liberar los nodos al terminar

    vector<string> lineas; //todas las lineas del fichero (se usan otra vez en la parte 2)
    string linea;
    while (getline(in, linea)) {
        lineas.push_back(linea);
    }

    vector<string> pendientes = lineas; //lineas que todavia no se han podido resolver

    while (!pendientes.empty()) { //si hay linea en pendientes, seguimos iterando
        vector<string> siguientes;
        bool progreso = false;

        for (size_t i = 0; i < pendientes.size(); i++) { //lee cada linea de pendientes
            istringstream iss(pendientes[i]);
            string nombre, is_kw, tercera; //crea variables de la linea
            iss >> nombre >> is_kw >> tercera; //guarda variables de la linea en las var de antes

            //creo InfoNodo y una bandera para saber si esta linea ya se pudo resolver
            InfoNodo info;
            info.nombre = nombre;
            bool resuelto = false;

            //la 3 palabra es "at", "between" y en el caso en el q no sea ninguna de esas es from
            if (tercera == "at") {
                string coords;
                iss >> coords;

                //si no existe todavia, terminamos de rellenar el InfoNodo (tipo y coord) y creamos el nodo
                if (buscar_o_null(dict, nombre) == nullptr) {
                    info.tipo = "at";
                    info.coordenadas = poner_coord(coords);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info);
                    registro.nodos.push_back(nuevo);
                    dict.insert(nombre, nuevo);
                    progreso = true;
                }
                resuelto = true;
            }
            else if (tercera == "between") {
                string hijo1, and_kw, hijo2;
                iss >> hijo1 >> and_kw >> hijo2;

                //buscamos los 3 nodos (devuelve nullptr si alguno no existe todavia)
                BSNode<InfoNodo>* n_med = buscar_o_null(dict, nombre);
                BSNode<InfoNodo>* n1 = buscar_o_null(dict, hijo1);
                BSNode<InfoNodo>* n2 = buscar_o_null(dict, hijo2);

                //si tenemos los dos hijos, calculamos el del medio
                if (n_med == nullptr && n1 != nullptr && n2 != nullptr) {
                    info.tipo = "between";
                    info.coordenadas = calcular_coord_between(n1->elem.coordenadas, n2->elem.coordenadas);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info, n1, n2); //creamos nodo n1 es el left y n2 el right
                    registro.nodos.push_back(nuevo);
                    dict.insert(nombre, nuevo);
                    progreso = true;
                    resuelto = true;
                }
                //si tenemos el medio y n1, calculamos n2 (el otro extremo)
                else if (n_med != nullptr && n1 != nullptr && n2 == nullptr) {
                    info.nombre = hijo2;
                    info.tipo = "between";
                    info.coordenadas = calcular_coord_extremo(n_med->elem.coordenadas, n1->elem.coordenadas);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info, n_med, n1);
                    registro.nodos.push_back(nuevo);
                    dict.insert(hijo2, nuevo);
                    progreso = true;
                    resuelto = true;
                }
                //si tenemos el medio y n2, calculamos n1 (el otro extremo)
                else if (n_med != nullptr && n1 == nullptr && n2 != nullptr) {
                    info.nombre = hijo1;
                    info.tipo = "between";
                    info.coordenadas = calcular_coord_extremo(n_med->elem.coordenadas, n2->elem.coordenadas);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info, n_med, n2);
                    registro.nodos.push_back(nuevo);
                    dict.insert(hijo1, nuevo);
                    progreso = true;
                    resuelto = true;
                }
                //si ya existen los 3, no hace falta volver a insertarlos
                else if (n_med != nullptr && n1 != nullptr && n2 != nullptr) {
                    resuelto = true;
                }
            }
            else {
                string from_kw, padre;
                iss >> from_kw >> padre;

                //buscamos hijo y padre (devuelve nullptr si alguno no existe todavia)
                BSNode<InfoNodo>* n_hijo = buscar_o_null(dict, nombre);
                BSNode<InfoNodo>* n_padre = buscar_o_null(dict, padre);

                //si tenemos al padre, calculamos el hijo
                if (n_hijo == nullptr && n_padre != nullptr) {
                    info.tipo = "from";
                    info.coordenadas = calcular_coord_hijo(tercera, n_padre->elem.coordenadas);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info, n_padre, nullptr);
                    registro.nodos.push_back(nuevo);
                    dict.insert(nombre, nuevo);
                    progreso = true;
                    resuelto = true;
                }
                //si tenemos al hijo pero no al padre, calculamos el padre al reves
                else if (n_hijo != nullptr && n_padre == nullptr) {
                    info.nombre = padre;
                    info.tipo = "from";
                    info.coordenadas = calcular_coord_padre(tercera, n_hijo->elem.coordenadas);
                    BSNode<InfoNodo>* nuevo = new BSNode<InfoNodo>(info, n_hijo, nullptr);
                    registro.nodos.push_back(nuevo);
                    dict.insert(padre, nuevo);
                    progreso = true;
                    resuelto = true;
                }
                //si ya existen los 2, no hace falta volver a insertarlos
                else if (n_hijo != nullptr && n_padre != nullptr) {
                    resuelto = true;
                }
            }

            //si no se pudo resolver esta linea, la guardamos para la siguiente vuelta
            if (!resuelto) {
                siguientes.push_back(pendientes[i]);
            }
        }

        if (!progreso) { //si no se ha podido avanzar, las lineas que quedan no se pueden resolver de una en una
            break;
        }

        pendientes = siguientes;
    }

    BSNode<InfoNodo>* shovel = buscar_o_null(dict, "SHOVEL");
    if (shovel == nullptr) {
        cerr << "No se pudo calcular la posicion de SHOVEL." << endl;
        return 1;
    }
    cout << "Parte 1 (SHOVEL): " << shovel->elem.coordenadas.x << "," << shovel->elem.coordenadas.y << endl;

    resolver_parte2(lineas, "X");

    return 0;
}