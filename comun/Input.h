#ifndef INPUT_H
#define INPUT_H

#include <fstream>
#include <iostream>
#include <string>

// Abre el fichero de entrada del dia sin tener que redirigirlo con '<'.
//  - Si path no esta vacio, abre ese fichero (p. ej. ./dia01 example.txt).
//  - Si esta vacio, busca "input.txt" en el directorio actual y, si no esta,
//    junto al ejecutable (asi funciona tanto ./dia01 como ./dia01_hash/dia01).
// Devuelve false (y avisa por cerr) si no consigue abrir ningun fichero.
inline bool openInput(std::ifstream &in, const std::string &path, const char *argv0) {
    if (!path.empty()) {
        in.open(path);
        if (!in) std::cerr << "Error: no se puede abrir '" << path << "'" << std::endl;
        return static_cast<bool>(in);
    }

    in.open("input.txt");
    if (in) return true;

    std::string exe = argv0 ? argv0 : "";
    size_t slash = exe.find_last_of('/');
    if (slash != std::string::npos) {
        std::string candidate = exe.substr(0, slash + 1) + "input.txt";
        in.clear();
        in.open(candidate);
        if (in) return true;
    }

    std::cerr << "Error: no se encuentra input.txt (ni en el directorio actual ni junto al ejecutable)" << std::endl;
    return false;
}

#endif // INPUT_H
