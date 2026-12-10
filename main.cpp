#include <iostream>
#include <algorithm>
#include <limits>
#include <sstream>
#include <functional>
#include <iomanip>
#include <cmath>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
#include "Vibracion.h"

using namespace std;

// Manejo de errores estilo Stroustrup (Capitulo 5)
void error(const string& mensaje) {
    throw runtime_error(mensaje);
}

// Lectura segura de valores estrictamente positivos
double leer_positivo(const string& etiqueta) {
    double val = 0.0;
    cout << etiqueta;
    if (!(cin >> val) || !isfinite(val) || val <= 0.0) {
        error("Valor invalido. Debe ingresar un numero mayor que cero.");
    }
    return val;
}

// Menu de rigidez estructural (Seccion 4.4.1 - switch)
double obtener_rigidez_estructura(string& nombre_estructura, bool& es_viga) {
    cout << "\n--- SELECCION DE RIGIDEZ ESTRUCTURAL (k) ---\n";
    cout << "  0. Ingresar rigidez k directamente (N/m)\n";
    cout << "  [PORTICOS - vibracion lateral]\n";
    cout << "  1. Viga rigida:              k = 24*E*I / h^3\n";
    cout << "  2. Bases articuladas:        k = 6*E*I / h^3\n";
    cout << "  3. Viga flexible:            k = (24*E*Ic / h^3) * (6*rho + 1) / (6*rho + 4)\n";
    cout << "  4. Distinta altura:          k = 12*E*I * (1/h1^3 + 1/h2^3)\n";
    cout << "  5. Dos vanos (viga rigida):  k = 36*E*I / h^3\n";
    cout << "  6. Muro y portico:           k = k_muro + 24*E*Ic / h^3\n";
    cout << "  [VIGAS - vibracion vertical]\n";
    cout << "  7. Biapoyada, carga central: k = 48*E*I / L^3\n";
    cout << "  8. Biapoyada, repartida:     k = 384*E*I / (5*L^3)\n";
    cout << "  9. Voladizo, carga en punta: k = 3*E*I / L^3\n";
    cout << " 10. Voladizo, repartida:      k = 8*E*I / L^3\n";
    cout << " 11. Biempotrada, central:     k = 192*E*I / L^3\n";
    cout << " 12. Empotrada y apoyada:      k = 768*E*I / (7*L^3)\n";
    cout << "Elija una opcion (0-12): ";

    int opcion = -1;
    if (!(cin >> opcion)) error("Opcion no numerica.");

    es_viga = (opcion >= 7 && opcion <= 12);

    switch (opcion) {
    case 0: {
        nombre_estructura = "Rigidez directa definida por usuario";
        return leer_positivo("Ingrese rigidez k (N/m): ");
    }
    case 1: {
        nombre_estructura = "Portico - Viga rigida";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de columna I (m^4): ");
        double h = leer_positivo("Altura h (m): ");
        return (24.0 * E * I) / pow(h, 3);
    }
    case 2: {
        nombre_estructura = "Portico - Bases articuladas";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de columna I (m^4): ");
        double h = leer_positivo("Altura h (m): ");
        return (6.0 * E * I) / pow(h, 3);
    }
    case 3: {
        nombre_estructura = "Portico - Viga flexible";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double Ic = leer_positivo("Inercia de columna Ic (m^4): ");
        double h = leer_positivo("Altura h (m): ");
        double rho = leer_positivo("Relacion de rigidez viga/columna (rho): ");
        return ((24.0 * E * Ic) / pow(h, 3)) * ((6.0 * rho + 1.0) / (6.0 * rho + 4.0));
    }
    case 4: {
        nombre_estructura = "Portico - Columnas de distinta altura";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de columnas I (m^4): ");
        double h1 = leer_positivo("Altura columna 1, h1 (m): ");
        double h2 = leer_positivo("Altura columna 2, h2 (m): ");
        return 12.0 * E * I * ((1.0 / pow(h1, 3)) + (1.0 / pow(h2, 3)));
    }
    case 5: {
        nombre_estructura = "Portico - Dos vanos (viga rigida)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de columnas I (m^4): ");
        double h = leer_positivo("Altura h (m): ");
        return (36.0 * E * I) / pow(h, 3);
    }
    case 6: {
        nombre_estructura = "Sistema dual - Muro y portico";
        double k_muro = leer_positivo("Rigidez del muro k_muro (N/m): ");
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double Ic = leer_positivo("Inercia de columnas Ic (m^4): ");
        double h = leer_positivo("Altura h (m): ");
        return k_muro + (24.0 * E * Ic) / pow(h, 3);
    }
    case 7: {
        nombre_estructura = "Viga biapoyada (carga central)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Luz de la viga L (m): ");
        return (48.0 * E * I) / pow(L, 3);
    }
    case 8: {
        nombre_estructura = "Viga biapoyada (carga repartida)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Luz de la viga L (m): ");
        return (384.0 * E * I) / (5.0 * pow(L, 3));
    }
    case 9: {
        nombre_estructura = "Viga en voladizo (carga en punta)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Longitud L (m): ");
        return (3.0 * E * I) / pow(L, 3);
    }
    case 10: {
        nombre_estructura = "Viga en voladizo (carga repartida)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Longitud L (m): ");
        return (8.0 * E * I) / pow(L, 3);
    }
    case 11: {
        nombre_estructura = "Viga biempotrada (carga central)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Luz de la viga L (m): ");
        return (192.0 * E * I) / pow(L, 3);
    }
    case 12: {
        nombre_estructura = "Viga empotrada y apoyada (carga central)";
        double E = leer_positivo("Modulo de elasticidad E (Pa): ");
        double I = leer_positivo("Inercia de viga I (m^4): ");
        double L = leer_positivo("Luz de la viga L (m): ");
        return (768.0 * E * I) / (7.0 * pow(L, 3));
    }
    default:
        error("Opcion de estructura fuera de rango (elija un numero de 0 a 12).");
        return 0.0;
    }
}

// Validacion de regimen subamortiguado (0 < zeta < 1)
void validar_parametros(const ParametrosSistema& p) {
    if (p.masa <= 0.0) error("La masa (m) debe ser mayor que cero.");
    if (p.rigidez <= 0.0) error("La rigidez (k) debe ser mayor que cero.");
    if (p.amortiguamiento <= 0.0) {
        error("El amortiguamiento (c) debe ser mayor que cero.");
    }

    double c_critico = 2.0 * sqrt(p.rigidez * p.masa);
    double zeta = p.amortiguamiento / c_critico;

    if (zeta >= 1.0) {
        error("El sistema NO es subamortiguado (zeta >= 1.0). Reduzca 'c' o aumente 'k' o 'm'.");
    }
}

// Calculo de constantes, flechas estatica/dinamica y simulacion temporal
ResultadosVibracion calcular_subamortiguado(const ParametrosSistema& p, double t_max, double dt) {
    if (!isfinite(t_max) || !isfinite(dt) || t_max <= 0.0 || dt <= 0.0 || dt > t_max || t_max / dt > 20000) {
        error("Intervalo de tiempo (t_max) o paso (dt) invalidos.");
    }

    ResultadosVibracion res;

    // 1. Propiedades no amortiguadas
    res.omega_n = sqrt(p.rigidez / p.masa);
    res.f_n = res.omega_n / (2.0 * pi);
    res.periodo_n = (2.0 * pi) / res.omega_n;

    // 2. Propiedades de amortiguamiento
    res.c_critico = 2.0 * sqrt(p.rigidez * p.masa);
    res.zeta = p.amortiguamiento / res.c_critico;

    // 3. Propiedades amortiguadas
    double factor_sqrt = sqrt(1.0 - (res.zeta * res.zeta));
    res.omega_d = res.omega_n * factor_sqrt;
    res.f_d = res.omega_d / (2.0 * pi);
    res.periodo_d = (2.0 * pi) / res.omega_d;

    // 4. Decremento logaritmico y razon por ciclo
    res.decremento_log = (2.0 * pi * res.zeta) / factor_sqrt;
    res.razon_ciclos = exp(-res.decremento_log);

    // 5. Constantes de integracion y envolvente
    double A = p.pos_inicial;
    double B = (p.vel_inicial + res.zeta * res.omega_n * p.pos_inicial) / res.omega_d;

    // Coeficientes de desplazamiento, velocidad y aceleracion.
    res.A = A;
    res.B = B;
    res.lambda = res.zeta * res.omega_n;
    res.C = -res.lambda * A + res.omega_d * B;
    res.D = -res.lambda * B - res.omega_d * A;
    res.E = -res.lambda * res.C + res.omega_d * res.D;
    res.F = -res.lambda * res.D - res.omega_d * res.C;

    res.amplitud_env = sqrt((A * A) + (B * B));
    res.fase_rad = atan2(A, B);

    // 6. Flecha estatica (dst = m*g/k) y busqueda precisa de la flecha dinamica maxima
    res.flecha_estatica = (p.masa * g) / p.rigidez;
    res.flecha_dinamica_max = fabs(p.pos_inicial);
    res.tiempo_flecha_max = 0.0;

    constexpr int muestras_pico = 2000;
    for (int i = 0; i <= muestras_pico; ++i) {
        double t_m = (t_max * i) / muestras_pico;
        double x_m = exp(-res.zeta * res.omega_n * t_m)
                     * (A * cos(res.omega_d * t_m) + B * sin(res.omega_d * t_m));
        if (fabs(x_m) > res.flecha_dinamica_max) {
            res.flecha_dinamica_max = fabs(x_m);
            res.tiempo_flecha_max = t_m;
        }
    }
    res.flecha_total_max = res.flecha_estatica + res.flecha_dinamica_max;

    // 7. Simulacion temporal para la tabla (Seccion 4.6)
    for (size_t i = 0; i <= static_cast<size_t>(ceil(t_max / dt)); ++i) {
        double t = min(t_max, i * dt);
        double env = res.amplitud_env * exp(-res.zeta * res.omega_n * t);
        double x_t = exp(-res.zeta * res.omega_n * t) * (A * cos(res.omega_d * t) + B * sin(res.omega_d * t));

        res.tiempos.push_back(t);
        res.posiciones.push_back(x_t);
        res.env_superior.push_back(env);
        res.env_inferior.push_back(-env);
    }

    return res;
}

// Reporte en consola
void mostrar_reporte(const ResultadosVibracion& res, const ParametrosSistema& p) {
    cout << fixed << setprecision(4);
    cout << "\n========================================================================\n";
    cout << "        ANALISIS DE VIBRACION LIBRE SUBAMORTIGUADA                      \n";
    cout << "========================================================================\n";
    cout << "Estructura seleccionada:            " << p.tipo_estructura << '\n';
    cout << "Rigidez equivalente (k):            " << p.rigidez << " N/m\n";
    cout << "Masa (m):                           " << p.masa << " kg\n";
    cout << "Amortiguamiento (c):                " << p.amortiguamiento << " N*s/m\n";
    cout << "------------------------------------------------------------------------\n";
    cout << "CONSTANTES DINAMICAS:\n";
    cout << "  Frecuencia natural (wn):          " << res.omega_n << " rad/s  (" << res.f_n << " Hz)\n";
    cout << "  Periodo natural (Tn):             " << res.periodo_n << " s\n";
    cout << "  Amortiguamiento critico (cc):     " << res.c_critico << " N*s/m\n";
    cout << "  Factor de amortiguamiento (zeta): " << res.zeta << "  (" << res.zeta * 100.0 << "%)\n";
    cout << "  Frecuencia amortiguada (wd):      " << res.omega_d << " rad/s  (" << res.f_d << " Hz)\n";
    cout << "  Periodo amortiguado (Td):         " << res.periodo_d << " s\n";
    cout << "  Decremento logaritmico (delta):   " << res.decremento_log << '\n';
    cout << "  Razon de amplitudes (x_i+1/x_i):  " << res.razon_ciclos << '\n';
    cout << "  Amplitud inicial envolvente (Ae): " << res.amplitud_env << " m\n";
    cout << "  Angulo de fase (phi):             " << res.fase_rad << " rad\n";
    cout << "------------------------------------------------------------------------\n";
    cout << "ECUACIONES DEL MOVIMIENTO (t en segundos):\n";
    cout << defaultfloat << setprecision(10);
    cout << "  A = " << res.A << " m\n";
    cout << "  B = " << res.B << " m\n";
    cout << "  lambda = " << res.lambda << " 1/s\n";
    cout << "  C = " << res.C << " m/s\n";
    cout << "  D = " << res.D << " m/s\n";
    cout << "  E = " << res.E << " m/s^2\n";
    cout << "  F = " << res.F << " m/s^2\n";
    auto mostrar_ecuacion = [&](const string& nombre, double a, double b,
                                const string& unidad) {
        cout << "  " << nombre << " = exp(-" << res.lambda << "t)("
             << a << "*cos(" << res.omega_d << "*t)"
             << (b < 0.0 ? " - " : " + ") << fabs(b)
             << "*sin(" << res.omega_d << "*t)) [" << unidad << "]\n";
    };
    mostrar_ecuacion("x(t)", res.A, res.B, "m");
    mostrar_ecuacion("v(t)", res.C, res.D, "m/s");
    mostrar_ecuacion("a(t)", res.E, res.F, "m/s^2");
    cout << fixed << setprecision(4);
    cout << "------------------------------------------------------------------------\n";
    cout << "FLECHAS (DEFORMACIONES):\n";
    cout << "  Flecha estatica (dst = m*g/k):    " << res.flecha_estatica << " m  ("
         << res.flecha_estatica * 1000.0 << " mm)\n";
    cout << "  Flecha dinamica max (|x(t)|max):  " << res.flecha_dinamica_max << " m  ("
         << res.flecha_dinamica_max * 1000.0 << " mm) en t = " << res.tiempo_flecha_max << " s\n";
    cout << "  Flecha total max (dst + d_din):   " << res.flecha_total_max << " m  ("
         << res.flecha_total_max * 1000.0 << " mm)\n";
    if (!p.es_viga) {
        cout << "  *Nota portico: dst corresponde al desplazamiento lateral equivalente bajo W = m*g.\n";
    }
    cout << "------------------------------------------------------------------------\n";
    cout << "  Tiempo t (s)  |  Env. Inf -Ae(t) |  Posicion x(t)  |  Env. Sup +Ae(t)\n";
    cout << "------------------------------------------------------------------------\n";

    for (size_t i = 0; i < res.tiempos.size(); ++i) {
        cout << setw(12) << res.tiempos[i] << "    |"
             << setw(15) << res.env_inferior[i] << "  |"
             << setw(15) << res.posiciones[i] << "  |"
             << setw(15) << res.env_superior[i] << '\n';
    }
    cout << "========================================================================\n";
}

// Generador de grafica vectorial (.svg) de la oscilacion y envolventes (Cap. 10)
void generar_grafica_svg(const ResultadosVibracion& res, const ParametrosSistema& p,
                         double t_max, const string& nombre_archivo) {
    ofstream archivo(nombre_archivo);
    if (!archivo) {
        error("No se pudo crear el archivo de grafica: " + nombre_archivo);
    }

    constexpr double W = 900.0;
    constexpr double H = 500.0;
    constexpr double m_izq = 75.0, m_der = 40.0, m_sup = 65.0, m_inf = 60.0;
    const double ancho_graf = W - m_izq - m_der;
    const double alto_graf  = H - m_sup - m_inf;

    double y_max = (res.amplitud_env > 1e-12) ? (res.amplitud_env * 1.15) : 1.0;

    auto map_x = [&](double t) {
        return m_izq + (t / t_max) * ancho_graf;
    };
    auto map_y = [&](double x) {
        return m_sup + ((y_max - x) / (2.0 * y_max)) * alto_graf;
    };

    double y_cero = map_y(0.0);
    double A = p.pos_inicial;
    double B = (p.vel_inicial + res.zeta * res.omega_n * p.pos_inicial) / res.omega_d;

    archivo << fixed << setprecision(2);
    archivo << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << W
            << "\" height=\"" << H << "\" viewBox=\"0 0 " << W << " " << H << "\">\n";
    archivo << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\" />\n";

    // Cuadricula
    for (int i = 0; i <= 10; ++i) {
        double gx = m_izq + (ancho_graf * i) / 10.0;
        archivo << "  <line x1=\"" << gx << "\" y1=\"" << m_sup << "\" x2=\"" << gx
                << "\" y2=\"" << (H - m_inf) << "\" stroke=\"#ececec\" stroke-width=\"1\" />\n";
    }
    for (int i = 0; i <= 4; ++i) {
        double gy = m_sup + (alto_graf * i) / 4.0;
        archivo << "  <line x1=\"" << m_izq << "\" y1=\"" << gy << "\" x2=\"" << (W - m_der)
                << "\" y2=\"" << gy << "\" stroke=\"#ececec\" stroke-width=\"1\" />\n";
    }

    // Ejes principales
    archivo << "  <line x1=\"" << m_izq << "\" y1=\"" << y_cero << "\" x2=\"" << (W - m_der)
            << "\" y2=\"" << y_cero << "\" stroke=\"#333333\" stroke-width=\"1.5\" />\n";
    archivo << "  <line x1=\"" << m_izq << "\" y1=\"" << m_sup << "\" x2=\"" << m_izq
            << "\" y2=\"" << (H - m_inf) << "\" stroke=\"#333333\" stroke-width=\"1.5\" />\n";

    // Curvas con 600 puntos suaves
    constexpr int N = 600;
    string pts_onda, pts_env_sup, pts_env_inf;

    for (int i = 0; i <= N; ++i) {
        double t = (t_max * i) / N;
        double decaimiento = exp(-res.zeta * res.omega_n * t);
        double env = res.amplitud_env * decaimiento;
        double x_t = decaimiento * (A * cos(res.omega_d * t) + B * sin(res.omega_d * t));

        double px = map_x(t);
        pts_onda    += to_string(px) + "," + to_string(map_y(x_t)) + " ";
        pts_env_sup += to_string(px) + "," + to_string(map_y(env)) + " ";
        pts_env_inf += to_string(px) + "," + to_string(map_y(-env)) + " ";
    }

    // Envolventes punteadas (rojo) y respuesta x(t) (azul)
    archivo << "  <polyline fill=\"none\" stroke=\"#d9534f\" stroke-width=\"1.8\" "
            << "stroke-dasharray=\"6,4\" points=\"" << pts_env_sup << "\" />\n";
    archivo << "  <polyline fill=\"none\" stroke=\"#d9534f\" stroke-width=\"1.8\" "
            << "stroke-dasharray=\"6,4\" points=\"" << pts_env_inf << "\" />\n";
    archivo << "  <polyline fill=\"none\" stroke=\"#0275d8\" stroke-width=\"2.5\" "
            << "points=\"" << pts_onda << "\" />\n";

    // Titulo y resumen de constantes + flechas
    archivo << "  <text x=\"" << (W / 2.0) << "\" y=\"26\" text-anchor=\"middle\" "
            << "font-family=\"Arial, sans-serif\" font-size=\"16\" font-weight=\"bold\" fill=\"#222\">\n"
            << "    Vibracion Libre Subamortiguada: " << p.tipo_estructura << "\n  </text>\n";

    archivo << setprecision(4);
    archivo << "  <text x=\"" << (W / 2.0) << "\" y=\"48\" text-anchor=\"middle\" "
            << "font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#555\">\n"
            << "    zeta=" << res.zeta << " | Td=" << res.periodo_d
            << " s | delta=" << res.decremento_log
            << " | dst=" << res.flecha_estatica << " m | d_din=" << res.flecha_dinamica_max << " m\n  </text>\n";

    // Etiquetas de ejes
    archivo << setprecision(2);
    archivo << "  <text x=\"" << (m_izq + ancho_graf / 2.0) << "\" y=\"" << (H - 18.0)
            << "\" text-anchor=\"middle\" font-family=\"Arial\" font-size=\"13\" fill=\"#222\">Tiempo t (s)</text>\n";
    archivo << "  <text x=\"" << (W - m_der) << "\" y=\"" << (y_cero + 18.0)
            << "\" text-anchor=\"end\" font-family=\"Arial\" font-size=\"11\" fill=\"#444\">" << t_max << " s</text>\n";

    archivo << setprecision(4);
    archivo << "  <text x=\"" << (m_izq - 8.0) << "\" y=\"" << (m_sup + 5.0)
            << "\" text-anchor=\"end\" font-family=\"Arial\" font-size=\"11\" fill=\"#444\">+" << y_max << " m</text>\n";
    archivo << "  <text x=\"" << (m_izq - 8.0) << "\" y=\"" << (y_cero + 4.0)
            << "\" text-anchor=\"end\" font-family=\"Arial\" font-size=\"11\" fill=\"#444\">0</text>\n";
    archivo << "  <text x=\"" << (m_izq - 8.0) << "\" y=\"" << (H - m_inf)
            << "\" text-anchor=\"end\" font-family=\"Arial\" font-size=\"11\" fill=\"#444\">-" << y_max << " m</text>\n";

    // Leyenda
    archivo << "  <line x1=\"" << (W - 220) << "\" y1=\"85\" x2=\"" << (W - 190)
            << "\" y2=\"85\" stroke=\"#0275d8\" stroke-width=\"2.5\" />\n";
    archivo << "  <text x=\"" << (W - 182) << "\" y=\"89\" font-family=\"Arial\" font-size=\"12\" fill=\"#222\">Respuesta x(t)</text>\n";

    archivo << "  <line x1=\"" << (W - 220) << "\" y1=\"105\" x2=\"" << (W - 190)
            << "\" y2=\"105\" stroke=\"#d9534f\" stroke-width=\"1.8\" stroke-dasharray=\"6,4\" />\n";
    archivo << "  <text x=\"" << (W - 182) << "\" y=\"109\" font-family=\"Arial\" font-size=\"12\" fill=\"#222\">Envolvente +-Ae*e^(-z*wn*t)</text>\n";

    archivo << "</svg>\n";
    archivo.close();
}


// ============================================================
// VIBRACION FORZADA ARMONICA
// ============================================================
double leer_real(const string& etiqueta) {
    double v;
    cout << etiqueta;
    if (!(cin >> v) || !isfinite(v)) error("Numero invalido.");
    return v;
}

int leer_opcion(const string& etiqueta, int minimo, int maximo) {
    int v;
    cout << etiqueta;
    if (!(cin >> v) || v < minimo || v > maximo) error("Opcion invalida.");
    return v;
}

Excitacion leer_excitacion() {
    Excitacion f = {};
    cout << "\n--- TIPO DE EXCITACION ---\n"
         << "1. Fuerza armonica de amplitud constante\n"
         << "2. Rotor desbalanceado\n";
    f.rotor = leer_opcion("Opcion: ", 1, 2) == 2;
    cout << "1. Seno: F0*sin(w*t)\n2. Coseno: F0*cos(w*t)\n";
    f.seno = leer_opcion("Funcion: ", 1, 2) == 1;
    if (f.rotor) {
        f.masa_exc = leer_positivo("Masa excentrica (kg): ");
        f.excentricidad = leer_positivo("Excentricidad (m): ");
    } else {
        f.F0 = leer_positivo("Amplitud F0 (N): ");
    }
    cout << "1. rad/s\n2. Hz\n3. RPM\n";
    int unidad = leer_opcion("Unidad de frecuencia: ", 1, 3);
    f.omega = leer_positivo("Frecuencia de excitacion: ");
    if (unidad == 2) f.omega *= 2*pi;
    if (unidad == 3) f.omega *= 2*pi/60;
    if (f.rotor) f.F0 = f.masa_exc*f.excentricidad*f.omega*f.omega;
    if (!isfinite(f.F0) || !isfinite(f.omega)) error("Excitacion fuera de rango.");
    return f;
}

double Termino::evaluar(double t) const {
    return exp(-lambda*t)*((a+b*t)*cos(w*t)+(d+e*t)*sin(w*t));
}

Termino Termino::derivada() const {
    // Derivacion analitica, incluso cuando hay t*cos(w*t) o t*sin(w*t).
    return Termino{lambda, w, b-lambda*a+w*d, -lambda*b+w*e,
                    e-lambda*d-w*a, -lambda*e-w*b};
}

double ResultadoForzado::evaluar(int orden, double t) const {
    return h[orden].evaluar(t)+particular[orden].evaluar(t);
}

// Muestreo adaptado a las frecuencias, con refinamiento por biseccion
// de los ceros de la derivada. El maximo se restringe a [0,tmax].
static Pico buscar_pico(const function<double(double)>& y,
                        const function<double(double)>& dy,
                        double tmax, int n, double offset=0) {
    Pico p = {y(0)+offset,0};
    auto candidato = [&](double t) {
        double v = y(t)+offset;
        if (fabs(v)>fabs(p.valor)) p = Pico{v,t};
    };
    double a=0, da=dy(0);
    for (int i=1;i<=n;++i) {
        double b=tmax*(static_cast<double>(i)/n);
        double db=dy(b);
        candidato(b);
        if ((da<0 && db>0)||(da>0 && db<0)) {
            double lo=a, hi=b, dlo=da;
            for(int j=0;j<48;++j) {
                double mid=(lo+hi)/2, dm=dy(mid);
                if (dm==0) {lo=hi=mid;break;}
                if ((dlo<0 && dm<0)||(dlo>0 && dm>0)) {lo=mid;dlo=dm;}
                else hi=mid;
            }
            candidato((lo+hi)/2);
        }
        a=b; da=db;
    }
    return p;
}

static int numero_muestras(double frecuencia, double tmax, int minimo) {
    double n=ceil(80*frecuencia*tmax/(2*pi));
    if (!isfinite(n)||n>1000000) error("Intervalo demasiado largo para la frecuencia: reduzca t_max.");
    return max(minimo,static_cast<int>(n));
}

ResultadoForzado calcular_forzada(const ParametrosSistema& p, const Excitacion& f, double tmax) {
    if (!isfinite(p.masa)||!isfinite(p.rigidez)||!isfinite(p.amortiguamiento)||
        !isfinite(p.pos_inicial)||!isfinite(p.vel_inicial)||
        p.masa<=0||p.rigidez<=0||p.amortiguamiento<0||
        !isfinite(f.F0)||!isfinite(f.omega)||f.F0<=0||f.omega<=0||
        !isfinite(tmax)||tmax<=0) error("Parametros fisicos invalidos.");
    ResultadoForzado r = {};
    r.wn=sqrt(p.rigidez/p.masa);
    r.cc=2*p.masa*r.wn;
    r.zeta=p.amortiguamiento/r.cc;
    if (r.zeta>=1) error("Este modulo admite c=0 o amortiguamiento subcritico (0<zeta<1).");
    r.lambda=p.amortiguamiento/(2*p.masa);
    r.wd=r.wn*sqrt((1-r.zeta)*(1+r.zeta));
    r.r=f.omega/r.wn;
    r.xst=f.F0/p.rigidez;
    r.resonancia=p.amortiguamiento==0 && fabs(r.r-1)<=8*numeric_limits<double>::epsilon();
    if (r.resonancia) {
        // Resonancia ideal: no existe respuesta estacionaria acotada.
        r.D=r.X=numeric_limits<double>::infinity();
        r.fase=numeric_limits<double>::quiet_NaN();
        double Q=f.F0/(2*p.masa*r.wn);
        r.particular[0]=Termino{0,r.wn,0,f.seno?-Q:0,0,f.seno?0:Q};
    } else {
        // Usar atan2 para conservar el cuadrante del desfase.
        double u=(1-r.r)*(1+r.r), v=2*r.zeta*r.r;
        double den=hypot(u,v);
        r.D=1/den; r.X=r.xst*r.D;
        r.fase=atan2(v,u);
        // Particular como P*cos(w*t)+Q*sin(w*t).
        double P=r.xst*(u/den)/den;
        double Q=r.xst*(v/den)/den;
        r.particular[0]=Termino{0,f.omega,f.seno?-Q:P,0,f.seno?P:Q,0};
    }
    r.particular[1]=r.particular[0].derivada();
    r.A=p.pos_inicial-r.particular[0].evaluar(0);
    r.B=(p.vel_inicial-r.particular[1].evaluar(0)+r.lambda*r.A)/r.wd;
    r.h[0]=Termino{r.lambda,r.wd,r.A,0,r.B,0};
    for(int i=1;i<4;++i) {
        r.h[i]=r.h[i-1].derivada();
        r.particular[i]=r.particular[i-1].derivada();
    }
    if (!isfinite(r.A)||!isfinite(r.B)) error("Coeficientes fuera de rango numerico.");
    int n=numero_muestras(max(r.wn,f.omega),tmax,2000);
    for(int i=0;i<3;++i) {
        r.maximos[i]=buscar_pico([&](double t){return r.evaluar(i,t);},
            [&](double t){return r.evaluar(i+1,t);},tmax,n);
    }
    if(p.es_viga) r.total_viga=buscar_pico([&](double t){return r.evaluar(0,t);},
        [&](double t){return r.evaluar(1,t);},tmax,n,p.masa*g/p.rigidez);
    return r;
}

static string numero(double x) {
    ostringstream s; s<<setprecision(12)<<x; return s.str();
}

static string ecuacion(const Termino& q) {
    string pol;
    auto agregar=[&](double c, const string& expr) {
        if(c==0) return;
        if(pol.empty()) {if(c<0) pol+="-";}
        else pol+=(c<0?" - ":" + ");
        pol+=numero(fabs(c))+"*"+expr;
    };
    string co="cos("+numero(q.w)+"*t)", si="sin("+numero(q.w)+"*t)";
    agregar(q.a,co); agregar(q.b,"t*"+co);
    agregar(q.d,si); agregar(q.e,"t*"+si);
    if(pol.empty()) return "0";
    if(q.lambda!=0) return "exp(-"+numero(q.lambda)+"t)("+pol+")";
    return pol;
}

void mostrar_forzada(const ParametrosSistema& p, const Excitacion& f,
                      const ResultadoForzado& r, double tmax, double dt) {
    cout << defaultfloat << setprecision(10);
    cout << "\n========== VIBRACION FORZADA ARMONICA ==========";
    cout << "\nEstructura: "<<p.tipo_estructura
         << "\nm = "<<p.masa<<" kg | k = "<<p.rigidez<<" N/m | c = "<<p.amortiguamiento<<" N*s/m"
         << "\nx0 = "<<p.pos_inicial<<" m | v0 = "<<p.vel_inicial<<" m/s"
         << "\nRegimen: "<<(p.amortiguamiento==0?"SIN AMORTIGUAMIENTO":"SUBAMORTIGUADO")
         << "\nwn = "<<r.wn<<" rad/s | fn = "<<r.wn/(2*pi)<<" Hz | Tn = "<<2*pi/r.wn<<" s"
         << "\ncc = "<<r.cc<<" N*s/m | zeta = "<<r.zeta<<" | lambda = "<<r.lambda<<" 1/s"
         << "\nwd = "<<r.wd<<" rad/s | fd = "<<r.wd/(2*pi)<<" Hz | Td = "<<2*pi/r.wd<<" s";
    if(r.zeta>0) {
        double delta=2*pi*r.lambda/r.wd;
        cout<<"\nDecremento logaritmico = "<<delta<<" | razon por ciclo = "<<exp(-delta);
    }
    cout << "\n\n--- EXCITACION ---\n";
    if(f.rotor) cout<<"Rotor: me = "<<f.masa_exc<<" kg | e = "<<f.excentricidad<<" m\n";
    cout<<"F(t) = "<<f.F0<<"*"<<(f.seno?"sin":"cos")<<"("<<f.omega<<"*t) N"
        <<"\nw = "<<f.omega<<" rad/s | "<<f.omega/(2*pi)<<" Hz | "<<f.omega*60/(2*pi)<<" RPM"
        <<"\nPeriodo excitacion = "<<2*pi/f.omega<<" s"
        <<"\nr = "<<r.r<<" | F0/k = "<<r.xst<<" m\n";
    if(r.resonancia) {
        cout<<"RESONANCIA IDEAL SIN AMORTIGUAMIENTO: amplitud no acotada.\n"
            <<"No existe amplitud estacionaria ni desfase estacionario definido.\n";
    } else {
        cout<<"D = "<<r.D<<" | X = "<<r.X<<" m | desfase = "<<r.fase<<" rad ("<<r.fase*180/pi<<" grados)\n"
            <<"Amplitudes particulares: v = "<<r.X*f.omega<<" m/s | a = "<<r.X*f.omega*f.omega<<" m/s^2\n";
        if(p.amortiguamiento==0) cout<<"La componente libre no decae; la particular no es un estado limite.\n";
        if(fabs(r.r-1)<0.05) cout<<"AVISO: frecuencia proxima a la natural (criterio |r-1| < 0.05).\n";
        if(hypot((1-r.r)*(1+r.r),2*r.zeta*r.r)<1e-6)
            cout<<"Aviso: muy cerca de resonancia ideal; posible perdida de precision por cancelacion.\n";
    }
    cout<<"\n--- RESONANCIA Y MAXIMA RESPUESTA ---\n";
    if(r.zeta==0) {
        cout<<"Resonancia ideal: w = "<<r.wn<<" rad/s, "<<r.wn/(2*pi)<<" Hz, "<<r.wn*60/(2*pi)<<" RPM; pico sin limite.\n";

    } else if(r.zeta<1/sqrt(2.0)) {
        double s=sqrt(1-2*r.zeta*r.zeta);
        double rr=f.rotor?1/s:s, wr=r.wn*rr;
        double pico=1/(2*r.zeta*sqrt(1-r.zeta*r.zeta));
        cout<<"Frecuencia de maxima amplitud: "<<wr<<" rad/s | "<<wr/(2*pi)<<" Hz | "<<wr*60/(2*pi)<<" RPM\n"
            <<"r_pico = "<<rr<<" | "<<(f.rotor?"(r^2*D)_max":"D_max")<<" = "<<pico<<"\n"
            <<"X_max estacionaria = "<<(f.rotor?f.masa_exc*f.excentricidad/p.masa:r.xst)*pico<<" m\n";
        if(fabs(r.r/rr-1)<0.05) cout<<"AVISO: cerca de la frecuencia de maxima amplitud (5%).\n";
        cout<<"D(r=1) = "<<1/(2*r.zeta)<<" | desfase(r=1) = 90 grados\n";
    } else {
        cout<<"No existe pico de amplitud a frecuencia positiva finita.\n";
        if(f.rotor) cout<<"La amplitud tiende a me*e/m para w -> infinito.\n";
        else cout<<"La amplitud maxima limite es F0/k para w -> 0.\n";
    }
    cout<<"\n--- CONSTANTES Y ECUACIONES (t en segundos; angulos en radianes) ---\n"
        <<"A = "<<r.A<<" | B = "<<r.B<<"\n";
    const char* nombre[]={"x","v","a"};
    const char* unidad[]={"m","m/s","m/s^2"};
    for(int i=0;i<3;++i) {
        string total;
        if(r.resonancia) {
            Termino q=r.particular[i];
            q.a+=r.h[i].a; q.d+=r.h[i].d;
            total=ecuacion(q);
        } else if(ecuacion(r.h[i])=="0") total=ecuacion(r.particular[i]);
        else if(ecuacion(r.particular[i])=="0") total=ecuacion(r.h[i]);
        else total="("+ecuacion(r.h[i])+") + ("+ecuacion(r.particular[i])+")";
        cout<<nombre[i]<<"_h(t) = "<<ecuacion(r.h[i])<<"\n"
            <<nombre[i]<<"_p(t) = "<<ecuacion(r.particular[i])<<"\n"
            <<nombre[i]<<"(t) = "<<total<<" ["<<unidad[i]<<"]\n"
            <<"Envolventes homogeneas: +/- "<<hypot(r.h[i].a,r.h[i].d)<<"*exp(-"<<r.lambda<<"*t) ["<<unidad[i]<<"]\n";
        if(r.resonancia) {
            const Termino& h=r.h[i]; const Termino& q=r.particular[i];
            cout<<"Envolvente total: +/- sqrt(("<<numero(h.a+q.a)<<" + ("<<numero(q.b)<<")*t)^2 + ("
                <<numero(h.d+q.d)<<" + ("<<numero(q.e)<<")*t)^2) ["<<unidad[i]<<"]\n";
        }
        cout<<"\n";
    }
    cout<<"--- MAXIMOS ABSOLUTOS EN [0, "<<tmax<<"] s (busqueda numerica refinada) ---\n";
    for(int i=0;i<3;++i) cout<<"max |"<<nombre[i]<<"| = "<<fabs(r.maximos[i].valor)<<" "<<unidad[i]
        <<" | valor firmado = "<<r.maximos[i].valor<<" | t = "<<r.maximos[i].tiempo<<" s\n";
    if(p.es_viga) cout<<"Flecha estatica por peso propio de la masa: "<<p.masa*g/p.rigidez<<" m\n"
        <<"max |m*g/k + x(t)| = "<<fabs(r.total_viga.valor)<<" m en t = "<<r.total_viga.tiempo<<" s (sentido positivo hacia abajo).\n";
    else cout<<"No se suma m*g/k a la respuesta lateral o de direccion no especificada.\n";
    cout<<"\n--- TABLA TEMPORAL ---\n";
    cout<<setw(13)<<"t(s)"<<setw(16)<<"F(N)"<<setw(16)<<"x_h(m)"<<setw(16)<<"x_p(m)"
        <<setw(16)<<"x(m)"<<setw(16)<<"v(m/s)"<<setw(16)<<"a(m/s2)"<<"\n";
    cout<<scientific<<setprecision(6);
    size_t n=static_cast<size_t>(ceil(tmax/dt));
    for(size_t i=0;i<=n;++i) {
        double t=min(tmax,i*dt);
        cout<<setw(13)<<t<<setw(16)<<f.F0*(f.seno?sin(f.omega*t):cos(f.omega*t))
            <<setw(16)<<r.h[0].evaluar(t)<<setw(16)<<r.particular[0].evaluar(t)
            <<setw(16)<<r.evaluar(0,t)<<setw(16)<<r.evaluar(1,t)<<setw(16)<<r.evaluar(2,t)<<"\n";
    }
    cout<<defaultfloat;
}

// Grafica SVG con escala automatica, ejes y leyenda.
struct CurvaSVG {
    string nombre, color;
    function<double(double)> valor;
    bool punteada;
};
static void grafica(const string& archivo, const string& titulo,
        const string& ejeX, const string& ejeY, double xmax, int n,
        const vector<CurvaSVG>& curvas, bool simetrica) {
    const double W=1000,H=530,L=100,R=35,T=90,B=70;
    double ymin=0,ymax=0;
    vector<vector<double>> datos(curvas.size());
    for(size_t j=0;j<curvas.size();++j) {
        for(int i=0;i<=n;++i) {
            double x=xmax*i/n;
            double y=curvas[j].valor(x);
            datos[j].push_back(y);
            if(isfinite(y)) {ymin=min(ymin,y);ymax=max(ymax,y);}
        }
    }
    if(simetrica) {ymax=max(fabs(ymin),fabs(ymax));ymin=-ymax;}
    if(ymin==ymax) {ymin-=1;ymax+=1;}
    double margen=(ymax-ymin)*0.06;
    ymax+=margen; if(simetrica||ymin<0) ymin-=margen;
    auto px=[&](double x){return L+x/xmax*(W-L-R);};
    auto py=[&](double y){return T+(ymax-y)/(ymax-ymin)*(H-T-B);};
    ofstream out(archivo);
    if(!out) error("No se pudo escribir: "+archivo);
    out<<"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1000\" height=\"530\" viewBox=\"0 0 1000 530\">\n"
       <<"<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n"
       <<"<g font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#243244\">\n"
       <<"<text x=\"500\" y=\"27\" text-anchor=\"middle\" font-size=\"19\" font-weight=\"bold\">"<<titulo<<"</text>\n";
    auto linea=[&](double x1,double y1,double x2,double y2,const string& color){
        out<<"<line x1=\""<<x1<<"\" y1=\""<<y1<<"\" x2=\""<<x2<<"\" y2=\""<<y2<<"\" stroke=\""<<color<<"\"/>\n";
    };
    for(int i=0;i<=10;++i) {
        double x=xmax*i/10, xx=px(x);
        linea(xx,T,xx,H-B,"#e2e8f0");
        out<<"<text x=\""<<xx<<"\" y=\""<<H-B+20<<"\" text-anchor=\"middle\">"<<setprecision(4)<<x<<"</text>\n";
    }
    for(int i=0;i<=6;++i) {
        double y=ymin+(ymax-ymin)*i/6, yy=py(y);
        linea(L,yy,W-R,yy,"#e2e8f0");
        out<<"<text x=\""<<L-8<<"\" y=\""<<yy+4<<"\" text-anchor=\"end\">"<<setprecision(4)<<y<<"</text>\n";
    }
    linea(L,T,L,H-B,"#475569"); linea(L,H-B,W-R,H-B,"#475569");
    if(ymin<0 && ymax>0) linea(L,py(0),W-R,py(0),"#64748b");
    out<<"<text x=\"530\" y=\"512\" text-anchor=\"middle\">"<<ejeX<<"</text>\n"
       <<"<text x=\"21\" y=\"275\" transform=\"rotate(-90 21 275)\" text-anchor=\"middle\">"<<ejeY<<"</text>\n";
    for(size_t j=0;j<curvas.size();++j) {
        double lx=L+static_cast<double>(j)*(W-L-R)/curvas.size();
        out<<"<line x1=\""<<lx<<"\" x2=\""<<lx+20<<"\" y1=\"58\" y2=\"58\" stroke=\""<<curvas[j].color<<"\" stroke-width=\"2.5\""
           <<(curvas[j].punteada?" stroke-dasharray=\"5 4\"":"")<<"/>\n"
           <<"<text x=\""<<lx+25<<"\" y=\"62\">"<<curvas[j].nombre<<"</text>\n";
        bool abierto=false;
        for(int i=0;i<=n;++i) {
            double y=datos[j][i];
            if(!isfinite(y)) {if(abierto){out<<"\"/>\n";abierto=false;}continue;}
            if(!abierto) {
                out<<"<polyline fill=\"none\" stroke=\""<<curvas[j].color<<"\" stroke-width=\""<<(j==0?2.2:1.4)<<"\""
                   <<(curvas[j].punteada?" stroke-dasharray=\"5 4\"":"")<<" points=\"";
                abierto=true;
            }
            out<<fixed<<setprecision(3)<<px(xmax*i/n)<<","<<py(y)<<" ";
        }
        if(abierto)out<<"\"/>\n";
        out<<defaultfloat;
    }
    out<<"</g></svg>\n";
    if(!out) error("Error escribiendo: "+archivo);
    cout<<"[OK] "<<archivo<<"\n";
}
void generar_graficas_forzada(const ParametrosSistema&, const Excitacion& f,
                    const ResultadoForzado& r, double tmax) {
    int n=numero_muestras(max(r.wn,f.omega),tmax,1000);
    const char* archivo[]={"forzada_desplazamiento.svg","forzada_velocidad.svg","forzada_aceleracion.svg"};
    const char* titulo[]={"Desplazamiento","Velocidad","Aceleracion"};
    const char* unidad[]={"x (m)","v (m/s)","a (m/s2)"};
    for(int i=0;i<3;++i) {
        double amp=hypot(r.h[i].a,r.h[i].d);
        vector<CurvaSVG> c={
            {"Total","#1766b0",[&](double t){return r.evaluar(i,t);},false},
            {"Homogenea","#b66b13",[&](double t){return r.h[i].evaluar(t);},false},
            {"Particular","#14805d",[&](double t){return r.particular[i].evaluar(t);},false},
            {"Envolv. homogenea","#ba4851",[&](double t){return amp*exp(-r.lambda*t);},true},
            {"Envolv. inferior","#ba4851",[&](double t){return -amp*exp(-r.lambda*t);},true}
        };
        if(r.resonancia) {
            c[3].nombre="Envolv. total";
            c[3].valor=[&](double t){
                return hypot(r.h[i].a+r.particular[i].a+r.particular[i].b*t,
                             r.h[i].d+r.particular[i].d+r.particular[i].e*t);
            };
            c[4].valor=[&](double t){return -c[3].valor(t);};
        }
        grafica(archivo[i],titulo[i], "Tiempo (s)",unidad[i],tmax,n,c,true);
    }
    // Curvas de frecuencia. En c=0 se deja una franja sin unir
    // alrededor de la singularidad (r=1); no se inventa un pico finito.
    double xmax=max(3.0,min(10.0,r.r*1.2));
    if(r.zeta>0 && r.zeta<1/sqrt(2.0) && f.rotor)
        xmax=max(xmax,min(50.0,1.2/sqrt(1-2*r.zeta*r.zeta)));
    auto factor=[&](double q){
        if(r.zeta==0 && fabs(q-1)<xmax/3000)
            return numeric_limits<double>::quiet_NaN();
        return 1/hypot((1-q)*(1+q),2*r.zeta*q);
    };
    vector<CurvaSVG> ampl={{"D","#1766b0",factor,false}};
    if(f.rotor) ampl.push_back({"r^2 D","#14805d",[&](double q){return q*q*factor(q);},false});
    grafica("amplificacion_dinamica.svg",
        r.zeta==0?"Amplificacion dinamica (singularidad en r = 1)":"Amplificacion dinamica",
        "Relacion de frecuencias r","Factor de amplificacion",xmax,3000,ampl,false);
    grafica("desfase.svg","Desfase de la componente particular","Relacion de frecuencias r",
        "Fase (grados)",xmax,3000,{{"Desfase","#1766b0",[&](double q){
            if(r.zeta==0 && fabs(q-1)<xmax/3000) return numeric_limits<double>::quiet_NaN();
            return atan2(2*r.zeta*q,(1-q)*(1+q))*180/pi;
        },false}},false);
}
void abrir_grafica(const string& nombre) {
#ifdef _WIN32
    // Solo se invoca con nombres de archivo fijos definidos por este programa.
    string cmd="start \"\" \""+nombre+"\"";
    system(cmd.c_str());
#else
    (void)nombre; // El archivo SVG queda disponible para abrir manualmente.
#endif
}

// ============================================================
// PROGRAMA PRINCIPAL Y MENU
// ============================================================
int main() {
    while (true) {
        try {
            cout << "\n============================================\n"
                 << "   CALCULADORA DE DINAMICA ESTRUCTURAL V2\n"
                 << "============================================\n"
                 << "1. Vibracion libre subamortiguada\n"
                 << "2. Vibracion forzada armonica\n"
                 << "0. Salir\n";
            int modo=leer_opcion("Seleccione una opcion: ",0,2);
            if(modo==0) return 0;
            ParametrosSistema p = {};
            p.rigidez=obtener_rigidez_estructura(p.tipo_estructura,p.es_viga);
            cout<<"\n--- PROPIEDADES Y CONDICIONES INICIALES ---\n";
            p.masa=leer_positivo("Masa m (kg): ");
            p.amortiguamiento=leer_real("Amortiguamiento c (N*s/m): ");
            p.pos_inicial=leer_real("Desplazamiento inicial x0 (m): ");
            p.vel_inicial=leer_real("Velocidad inicial v0 (m/s): ");
            if(!isfinite(p.rigidez)||p.rigidez<=0) error("Rigidez invalida.");
            if(modo==1) validar_parametros(p);
            else if(p.amortiguamiento<0 || p.amortiguamiento/(2*sqrt(p.masa*p.rigidez))>=1)
                error("La forzada admite c=0 o 0<zeta<1.");
            Excitacion f = {};
            if(modo==2) f=leer_excitacion();
            cout<<"\n--- SIMULACION ---\n";
            double tmax=leer_positivo("Tiempo total (s): ");
            double dt=leer_positivo("Paso de tiempo (s): ");
            if(dt>tmax||tmax/dt>20000) error("Paso invalido o mas de 20000 intervalos.");
            if(modo==1) {
                ResultadosVibracion r=calcular_subamortiguado(p,tmax,dt);
                mostrar_reporte(r,p);
                generar_grafica_svg(r,p,tmax,"grafica_vibracion.svg");
                cout<<"[OK] grafica_vibracion.svg\n";
                abrir_grafica("grafica_vibracion.svg");
            } else {
                ResultadoForzado r=calcular_forzada(p,f,tmax);
                mostrar_forzada(p,f,r,tmax,dt);
                generar_graficas_forzada(p,f,r,tmax);
                abrir_grafica("forzada_desplazamiento.svg");
            }
        } catch(const exception& e) {
            cerr<<"\n[ERROR] "<<e.what()<<"\n";
            if(cin.eof()) return 0;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"Volviendo al menu.\n";
        }
    }
}
