/*
 * AoC 2026 - Dia 1: Dusty Shed (partes 1 y 2)
 *
 * Tecnica: TABLA HASH (HashTable<int> de la practica 3a).
 * Hay que contar cuantas veces aparece cada ID. La tabla hash guarda
 * ID -> veces que aparece.
 *  - Parte 1: producto de los 3 IDs MAS frecuentes.
 *  - Parte 2: producto de los 3 IDs MENOS frecuentes.
 * Uso: ./dia01 [fichero]   (por defecto lee input.txt)
 */
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../comun/HashTable.h"
#include "../comun/Input.h"

using namespace std;

struct Ranked {
    string id;
    long long value;   // Valor numerico del ID (para el producto y desempates)
    int freq;          // Veces que aparece
};

// Un ID valido es una secuencia no vacia de digitos que cabe en un long long
bool parseId(const string &s, long long &value) {
    if (s.empty() || s.size() > 18) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    value = stoll(s);
    return true;
}

// Ordena los IDs por frecuencia (descendente si mostFrequent, ascendente si
// no; a igual frecuencia, ID menor primero), muestra los 3 primeros y su
// producto. Devuelve false si el producto desborda.
bool solvePart(vector<Ranked> ranking, bool mostFrequent, const string &title) {
    sort(ranking.begin(), ranking.end(), [mostFrequent](const Ranked &a, const Ranked &b) {
        if (a.freq != b.freq) return mostFrequent ? a.freq > b.freq : a.freq < b.freq;
        return a.value < b.value;
    });

    cout << endl << "--- " << title << ": 3 IDs "
         << (mostFrequent ? "MAS" : "MENOS") << " frecuentes ---" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  " << i + 1 << ". ID " << ranking[i].id
             << " -> aparece " << ranking[i].freq << " veces" << endl;
    }

    // Si el 3.o empata con el 4.o, el top 3 no es unico: lo avisamos
    if (ranking.size() > 3 && ranking[3].freq == ranking[2].freq) {
        cerr << "Aviso (" << title << "): empate en el corte del top 3 ("
             << ranking[2].freq << " apariciones). IDs empatados:";
        for (const Ranked &r : ranking) {
            if (r.freq == ranking[2].freq) cerr << " " << r.id;
        }
        cerr << endl << "Se ha elegido el de menor ID; el resultado puede no ser el esperado." << endl;
    }

    long long product = 1;
    for (int i = 0; i < 3; i++) {
        if (__builtin_mul_overflow(product, ranking[i].value, &product)) {
            cerr << "Error (" << title << "): el producto desborda long long" << endl;
            return false;
        }
    }

    cout << "Solucion " << title << ": " << ranking[0].id << " x " << ranking[1].id
         << " x " << ranking[2].id << " = " << product << endl;
    return true;
}

int main(int argc, char *argv[]) {
    ifstream in;
    if (!openInput(in, argc > 1 ? argv[1] : "", argv[0])) return 1;

    HashTable<int> counts(1009);   // Primo para repartir mejor las claves
    vector<Ranked> ids;            // IDs distintos, para poder recorrerlos despues

    string token; // clave
    int invalid = 0;
    while (in >> token) {
        long long value;
        if (!parseId(token, value)) {
            cerr << "Aviso: se ignora el ID no valido '" << token << "'" << endl;
            invalid++;
            continue;
        }
        if (counts.contains(token)) {
            int c = counts.remove(token);   // Ya existia: actualizamos su contador
            counts.insert(token, c + 1);
        } else {
            counts.insert(token, 1);        // Primera aparicion
            ids.push_back({token, value, 0});
        }
    }

    if (ids.size() < 3) {
        cerr << "Error: hacen falta al menos 3 IDs distintos" << endl;
        return 1;
    }

    for (Ranked &r : ids) {
        r.freq = counts[r.id];
    }

    cout << "=== Dia 1: Dusty Shed ===" << endl;
    cout << "IDs leidos (distintos): " << ids.size();
    if (invalid > 0) cout << "  (ignorados: " << invalid << ")";
    cout << endl;

    if (!solvePart(ids, true, "Parte 1")) return 1;
    if (!solvePart(ids, false, "Parte 2")) return 1;
    return 0;
}
