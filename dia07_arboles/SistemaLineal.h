#ifndef SISTEMA_LINEAL_H
#define SISTEMA_LINEAL_H

#include <cstdlib>
#include <numeric>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "../comun/BSTreeDict.h"

// ---------------------------------------------------------------------------
// Fraccion exacta num/den (den > 0, siempre simplificada).
// Se usa en lugar de double para que la eliminacion gaussiana no acumule
// errores de redondeo. Las operaciones detectan el desbordamiento de
// long long y lanzan una excepcion en vez de dar un resultado erroneo.
// ---------------------------------------------------------------------------
class Fraccion {
private:
    long long num;
    long long den;

    static long long mul(long long a, long long b) {
        long long r;
        if (__builtin_mul_overflow(a, b, &r)) {
            throw std::overflow_error("Fraccion: desbordamiento en la multiplicacion");
        }
        return r;
    }

    static long long sum(long long a, long long b) {
        long long r;
        if (__builtin_add_overflow(a, b, &r)) {
            throw std::overflow_error("Fraccion: desbordamiento en la suma");
        }
        return r;
    }

    void simplificar() {
        if (den == 0) {
            throw std::domain_error("Fraccion: denominador cero");
        }
        if (den < 0) {
            num = -num;
            den = -den;
        }
        long long g = std::gcd(std::llabs(num), den);
        if (g > 1) {
            num /= g;
            den /= g;
        }
    }

public:
    Fraccion(long long n = 0, long long d = 1) : num(n), den(d) {
        simplificar();
    }

    bool esCero() const { return num == 0; }
    bool esEntera() const { return den == 1; }
    long long numerador() const { return num; }
    long long denominador() const { return den; }

    friend Fraccion operator+(const Fraccion& a, const Fraccion& b) {
        return Fraccion(sum(mul(a.num, b.den), mul(b.num, a.den)), mul(a.den, b.den));
    }

    friend Fraccion operator-(const Fraccion& a, const Fraccion& b) {
        return a + Fraccion(-b.num, b.den);
    }

    friend Fraccion operator*(const Fraccion& a, const Fraccion& b) {
        return Fraccion(mul(a.num, b.num), mul(a.den, b.den));
    }

    friend Fraccion operator/(const Fraccion& a, const Fraccion& b) {
        if (b.num == 0) {
            throw std::domain_error("Fraccion: division por cero");
        }
        return Fraccion(mul(a.num, b.den), mul(a.den, b.num));
    }

    friend std::ostream& operator<<(std::ostream& out, const Fraccion& f) {
        out << f.num;
        if (f.den != 1) {
            out << "/" << f.den;
        }
        return out;
    }
};


// ---------------------------------------------------------------------------
// Sistema de ecuaciones lineales sobre las posiciones de los puntos.
// Cada punto es una incognita (x, y); como las ecuaciones tienen los mismos
// coeficientes para x y para y, se resuelven las dos a la vez con dos
// terminos independientes (bx, by).
//
//   "A is at x,y"            ->  A          = (x, y)
//   "A is dx,dy from B"      ->  A - B      = (dx, dy)
//   "A is between B and C"   ->  2A - B - C = (0, 0)
//
// Se resuelve con eliminacion de Gauss-Jordan incremental: cada ecuacion
// nueva se reduce con los pivotes que ya existen y, si aporta informacion,
// se convierte en un pivote nuevo. Un punto esta determinado cuando su fila
// pivote no depende de ninguna otra incognita.
// ---------------------------------------------------------------------------
class SistemaLineal {
private:
    struct Termino {
        int var;
        Fraccion coef;
    };

    // Fila dispersa: solo los coeficientes no nulos, ordenados por var
    struct Ecuacion {
        std::vector<Termino> terminos;
        Fraccion bx;
        Fraccion by;
    };

    BSTreeDict<int> indices;            // nombre -> numero de incognita
    std::vector<std::string> nombres;   // numero de incognita -> nombre
    std::vector<int> filaPivote;        // incognita -> fila pivote (-1 si no tiene)
    std::vector<Ecuacion> pivotes;

    int indice(const std::string& nombre) {
        try {
            return indices.search(nombre);
        } catch (const std::runtime_error&) {
            int nuevo = static_cast<int>(nombres.size());
            indices.insert(nombre, nuevo);
            nombres.push_back(nombre);
            filaPivote.push_back(-1);
            return nuevo;
        }
    }

    static Fraccion coeficiente(const Ecuacion& e, int var) {
        for (const Termino& t : e.terminos) {
            if (t.var == var) {
                return t.coef;
            }
        }
        return Fraccion(0);
    }

    // e = e - c * p   (mezcla de dos listas ordenadas por var)
    static void restar(Ecuacion& e, const Fraccion& c, const Ecuacion& p) {
        std::vector<Termino> resultado;
        size_t i = 0, j = 0;

        while (i < e.terminos.size() || j < p.terminos.size()) {
            if (j == p.terminos.size() ||
                (i < e.terminos.size() && e.terminos[i].var < p.terminos[j].var)) {
                resultado.push_back(e.terminos[i++]);
            } else if (i == e.terminos.size() || p.terminos[j].var < e.terminos[i].var) {
                resultado.push_back({p.terminos[j].var, Fraccion(0) - c * p.terminos[j].coef});
                j++;
            } else {
                Fraccion valor = e.terminos[i].coef - c * p.terminos[j].coef;
                if (!valor.esCero()) {
                    resultado.push_back({e.terminos[i].var, valor});
                }
                i++;
                j++;
            }
        }

        e.terminos = resultado;
        e.bx = e.bx - c * p.bx;
        e.by = e.by - c * p.by;
    }

    // Construye una fila a partir de pares (var, coef), sumando repetidos
    static Ecuacion crear(std::vector<Termino> terminos, Fraccion bx, Fraccion by) {
        Ecuacion e;
        e.bx = bx;
        e.by = by;
        for (const Termino& t : terminos) {
            bool sumado = false;
            for (Termino& existente : e.terminos) {
                if (existente.var == t.var) {
                    existente.coef = existente.coef + t.coef;
                    sumado = true;
                }
            }
            if (!sumado) {
                // insercion ordenada
                size_t pos = 0;
                while (pos < e.terminos.size() && e.terminos[pos].var < t.var) pos++;
                e.terminos.insert(e.terminos.begin() + pos, t);
            }
        }
        std::vector<Termino> limpios;
        for (const Termino& t : e.terminos) {
            if (!t.coef.esCero()) limpios.push_back(t);
        }
        e.terminos = limpios;
        return e;
    }

    void anadirEcuacion(Ecuacion e) {

        // 1. Reducir con los pivotes existentes. Las filas pivote no contienen
        //    otras incognitas pivote, asi que basta una pasada.
        std::vector<int> varsPivote;
        for (const Termino& t : e.terminos) {
            if (filaPivote[t.var] != -1) {
                varsPivote.push_back(t.var);
            }
        }
        for (int v : varsPivote) {
            Fraccion c = coeficiente(e, v);
            if (!c.esCero()) {
                restar(e, c, pivotes[filaPivote[v]]);
            }
        }

        // 2. Si no queda ninguna incognita, la ecuacion era redundante
        if (e.terminos.empty()) {
            if (!e.bx.esCero() || !e.by.esCero()) {
                throw std::runtime_error("Sistema incompatible: hay instrucciones contradictorias");
            }
            return;
        }

        // 3. Normalizar respecto a la primera incognita, que sera el nuevo pivote
        int var = e.terminos[0].var;
        Fraccion c = e.terminos[0].coef;
        for (Termino& t : e.terminos) {
            t.coef = t.coef / c;
        }
        e.bx = e.bx / c;
        e.by = e.by / c;

        // 4. Eliminar la nueva incognita pivote de las filas anteriores (Gauss-Jordan)
        for (Ecuacion& p : pivotes) {
            Fraccion cp = coeficiente(p, var);
            if (!cp.esCero()) {
                restar(p, cp, e);
            }
        }

        filaPivote[var] = static_cast<int>(pivotes.size());
        pivotes.push_back(e);
    }

public:
    // "A is at x,y"
    void anadirFijo(const std::string& a, long long x, long long y) {
        anadirEcuacion(crear({{indice(a), Fraccion(1)}}, Fraccion(x), Fraccion(y)));
    }

    // "A is dx,dy from B"
    void anadirDesplazamiento(const std::string& a, const std::string& b, long long dx, long long dy) {
        anadirEcuacion(crear({{indice(a), Fraccion(1)}, {indice(b), Fraccion(-1)}},
                             Fraccion(dx), Fraccion(dy)));
    }

    // "A is between B and C"
    void anadirPuntoMedio(const std::string& a, const std::string& b, const std::string& c) {
        anadirEcuacion(crear({{indice(a), Fraccion(2)}, {indice(b), Fraccion(-1)}, {indice(c), Fraccion(-1)}},
                             Fraccion(0), Fraccion(0)));
    }

    // Si la posicion del punto esta determinada, la guarda en x, y y devuelve true
    bool posicion(const std::string& nombre, Fraccion& x, Fraccion& y) {
        int var;
        try {
            var = indices.search(nombre);
        } catch (const std::runtime_error&) {
            return false;   // el nombre no aparece en ninguna instruccion
        }

        int fila = filaPivote[var];
        if (fila == -1 || pivotes[fila].terminos.size() != 1) {
            return false;   // depende de alguna incognita libre
        }

        x = pivotes[fila].bx;
        y = pivotes[fila].by;
        return true;
    }

    int numIncognitas() const { return static_cast<int>(nombres.size()); }
    int rango() const { return static_cast<int>(pivotes.size()); }
};

#endif
