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
#endif
