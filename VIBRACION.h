#ifndef VIBRACION_H
#define VIBRACION_H
#include <vector>
#include <string>
constexpr double pi = 3.14159265358979323846;
constexpr double g = 9.81;
struct ParametrosSistema {
    std::string tipo_estructura;
    bool es_viga;
    double masa, rigidez, amortiguamiento, pos_inicial, vel_inicial;
};
struct ResultadosVibracion {
    double omega_n, f_n, periodo_n, c_critico, zeta;
    double omega_d, f_d, periodo_d, amplitud_env, fase_rad;
    double decremento_log, razon_ciclos;
    double A, B, lambda, C, D, E, F;
    double flecha_estatica, flecha_dinamica_max, tiempo_flecha_max, flecha_total_max;
    std::vector<double> tiempos, posiciones, env_superior, env_inferior;
};
void error(const std::string& mensaje);
double obtener_rigidez_estructura(std::string& nombre_estructura, bool& es_viga);
void validar_parametros(const ParametrosSistema& p);
ResultadosVibracion calcular_subamortiguado(const ParametrosSistema& p, double t_max, double dt);
void mostrar_reporte(const ResultadosVibracion& res, const ParametrosSistema& p);
void generar_grafica_svg(const ResultadosVibracion& res, const ParametrosSistema& p, double t_max, const std::string& nombre_archivo);


// Modulo de vibracion forzada armonica (1 GDL).
struct Excitacion {
    bool rotor, seno;
    double F0, omega, masa_exc, excentricidad;
};

// Termino exp(-lambda*t)*[(a+b*t)*cos(w*t)+(d+e*t)*sin(w*t)].
struct Termino {
    double lambda, w, a, b, d, e;
    double evaluar(double t) const;
    Termino derivada() const;
};

struct Pico {
    double valor, tiempo; // valor con signo; maximo por magnitud
};

struct ResultadoForzado {
    double wn, wd, zeta, cc, lambda, r, xst, D, X, fase;
    double A, B;
    bool resonancia;
    Termino h[4], particular[4]; // x, v, a, jerk
    Pico maximos[3];
    Pico total_viga;
    double evaluar(int orden, double t) const;
};

double leer_positivo(const std::string& etiqueta);
double leer_real(const std::string& etiqueta);
int leer_opcion(const std::string& etiqueta, int minimo, int maximo);
Excitacion leer_excitacion();
ResultadoForzado calcular_forzada(const ParametrosSistema& p,
    const Excitacion& f, double tmax);
void mostrar_forzada(const ParametrosSistema& p, const Excitacion& f,
    const ResultadoForzado& r, double tmax, double dt);
void generar_graficas_forzada(const ParametrosSistema& p, const Excitacion& f,
    const ResultadoForzado& r, double tmax);
void abrir_grafica(const std::string& nombre);
#endif
