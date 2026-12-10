#include <iostream>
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
    if (!(cin >> val) || val <= 0.0) {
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
    if (t_max <= 0.0 || dt <= 0.0 || dt > t_max) {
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
    for (double t = 0.0; t <= t_max + 1e-9; t += dt) {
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
        cout << "  " << nombre << " = exp(-" << res.lambda << "*t)*("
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

int main() {
    try {
        ParametrosSistema sistema;

        cout << "=== CALCULADORA ESTRUCTURAL DE VIBRACIONES SUBAMORTIGUADAS ===\n";

        // 1. Obtener rigidez k segun la estructura elegida
        sistema.rigidez = obtener_rigidez_estructura(sistema.tipo_estructura, sistema.es_viga);

        // 2. Obtener masa, amortiguamiento y condiciones iniciales
        cout << "\n--- PROPIEDADES INERCIALES Y CONDICIONES INICIALES ---\n";
        sistema.masa = leer_positivo("Ingrese la masa m (kg): ");
        sistema.amortiguamiento = leer_positivo("Ingrese el amortiguamiento c (N*s/m): ");

        cout << "Ingrese el desplazamiento inicial x0 (m): ";
        if (!(cin >> sistema.pos_inicial)) error("Entrada no numerica para x0.");

        cout << "Ingrese la velocidad inicial v0 (m/s): ";
        if (!(cin >> sistema.vel_inicial)) error("Entrada no numerica para v0.");

        // 3. Verificar regimen subamortiguado
        validar_parametros(sistema);

        // 4. Parametros de simulacion temporal
        cout << "\n--- PARAMETROS DE SIMULACION ---\n";
        double t_max = leer_positivo("Tiempo total de simulacion t_max (s): ");
        double dt = leer_positivo("Paso de tiempo dt (s): ");

        // 5. Ejecutar calculos, reporte en consola y grafica SVG
        ResultadosVibracion resultados = calcular_subamortiguado(sistema, t_max, dt);
        mostrar_reporte(resultados, sistema);

        string archivo_grafica = "grafica_vibracion.svg";
        generar_grafica_svg(resultados, sistema, t_max, archivo_grafica);
        cout << "\n[OK] Grafica generada exitosamente en: " << archivo_grafica << '\n';

        // Abre la grafica automaticamente en tu navegador de Windows
        system("start grafica_vibracion.svg");

        return 0;
    }
    catch (const exception& e) {
        cerr << "\n[ERROR]: " << e.what() << '\n';
        return 1;
    }
    catch (...) {
        cerr << "\n[ERROR DESCONOCIDO]: Fallo inesperado en la ejecucion.\n";
        return 2;
    }
}