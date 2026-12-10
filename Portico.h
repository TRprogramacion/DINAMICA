#ifndef PORTICO_H
#define PORTICO_H

#include <string>
#include <vector>
#include <functional>

constexpr double pi = 3.14159265358979323846;

// Portico de un nivel: dos columnas identicas empotradas y viga rigida.
struct ParametrosPortico {
    double h, b, d, E, m, zeta, u0, v0;
};

struct PropiedadesDinamicas {
    double I, k, wn, fn, Tn, ccr, c, lambda, wd, fd, Td, delta;
};

// Expresion compilada una sola vez; t siempre es el tiempo global.
class Expresion {
public:
    explicit Expresion(const std::string& texto);
    double evaluar(double t) const;
    const std::string& texto() const;
private:
    std::string fuente;
    std::function<double(double)> funcion;
};

struct Tramo {
    double inicio, fin;
    Expresion fuerza;
};

enum class Metodo { Trapecio, Simpson };

struct Configuracion {
    double tf, dt;
    Metodo metodo;
};

struct Estado {
    double u, v;
};

struct Muestra {
    double t, F, uh, uf, u, vh, vf, v, a, deriva;
    bool izquierda; // limite izquierdo de un salto de carga
};

struct Pico {
    double valor, t;
    bool izquierda;
};

struct Resultados {
    std::vector<Muestra> datos;
    Pico uMax, vMax, aMax, derivaMax;
};

// Interfaz del motor de calculo.
PropiedadesDinamicas calcular_propiedades(const ParametrosPortico& p);
void validar_carga(const std::vector<Tramo>& carga);
Resultados resolver_duhamel(const ParametrosPortico& p,
    const std::vector<Tramo>& carga, const Configuracion& conf);
void mostrar_propiedades(const ParametrosPortico& p,
    const PropiedadesDinamicas& d);
void mostrar_formulas(const ParametrosPortico& p,
    const PropiedadesDinamicas& d, const std::vector<Tramo>& carga,
    const Configuracion& conf);
void mostrar_maximos(const Resultados& r);
void exportar_resultados(const Resultados& r);
#endif
