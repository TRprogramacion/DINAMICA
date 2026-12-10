#include "Portico.h"
#include <iostream>
#include <cmath>
#include <cassert>
#include <iomanip>

using namespace std;

static int pasadas = 0;

void verificar(bool cond, const string& nombre) {
    if (!cond) {
        cerr << "[FALLO] " << nombre << "\n";
        exit(1);
    }
    ++pasadas;
    cout << "[OK] " << nombre << "\n";
}

int main() {
    // 1. Pruebas del analizador matematico (PPP Cap. 6)
    Expresion e1("2 + 3 * 4 ^ 2");
    verificar(fabs(e1.evaluar(0.0) - 50.0) < 1e-12, "Precedencia de operadores y potencia");

    Expresion e2("2 ^ 3 ^ 2");
    verificar(fabs(e2.evaluar(0.0) - 512.0) < 1e-12, "Asociatividad a la derecha de potencia");

    Expresion e3("50000 * sin(2 * pi * t) + 100 * exp(-t)");
    verificar(fabs(e3.evaluar(0.25) - (50000.0 + 100.0 * exp(-0.25))) < 1e-9, "Funciones trigonometricas y exponenciales");

    // 2. Propiedades dinamicas exactas
    ParametrosPortico p{3.5, 0.35, 0.45, 2.4e10, 25000.0, 0.05, 0.0, 0.0};
    PropiedadesDinamicas d = calcular_propiedades(p);
    double I_exp = 0.35 * pow(0.45, 3) / 12.0;
    double k_exp = 24.0 * 2.4e10 * I_exp / pow(3.5, 3);
    verificar(fabs(d.I - I_exp) < 1e-14, "Momento de inercia I = b*d^3/12");
    verificar(fabs(d.k - k_exp) < 1e-6, "Rigidez lateral de dos columnas empotradas k = 24EI/h^3");

    // 3. Validacion analitica exacta: carga escalon constante F0 = 50000 N
    double F0 = 50000.0;
    vector<Tramo> escalon = {{0.0, 2.0, Expresion("50000")}};
    Configuracion confS{2.0, 0.002, Metodo::Simpson};
    Resultados rS = resolver_duhamel(p, escalon, confS);

    double errMaxU = 0.0, errMaxV = 0.0;
    for (const auto& m : rS.datos) {
        double uExact = (F0 / d.k) * (1.0 - exp(-d.lambda * m.t) *
            (cos(d.wd * m.t) + (d.lambda / d.wd) * sin(d.wd * m.t)));
        double vExact = (F0 / (p.m * d.wd)) * exp(-d.lambda * m.t) * sin(d.wd * m.t);
        errMaxU = max(errMaxU, fabs(m.u - uExact));
        errMaxV = max(errMaxV, fabs(m.v - vExact));
    }
    verificar(errMaxU < 1e-9, "Exactitud de Simpson vs solucion analitica escalon en u(t)");
    verificar(errMaxV < 1e-8, "Exactitud de Simpson vs solucion analitica escalon en v(t)");

    // 4. Validacion de salto de carga (limite izquierdo t- vs derecho t+)
    vector<Tramo> pulso = {{0.0, 0.4, Expresion("50000")}, {0.4, 2.0, Expresion("0")}};
    Resultados rPulso = resolver_duhamel(p, pulso, {2.0, 0.005, Metodo::Simpson});
    bool encontroIzq = false, encontroDer = false;
    double aIzq = 0.0, aDer = 0.0;
    for (const auto& m : rPulso.datos) {
        if (fabs(m.t - 0.4) < 1e-9) {
            if (m.izquierda) { encontroIzq = true; aIzq = m.a; }
            else { encontroDer = true; aDer = m.a; }
        }
    }
    verificar(encontroIzq && encontroDer, "Deteccion de salto de carga en t = 0.4 s (t- y t+)");
    verificar(fabs((aIzq - aDer) - (F0 / p.m)) < 1e-9, "Salto exacto de aceleracion Delta(a) = Delta(F)/m");

    // 5. Vibracion libre con condiciones iniciales
    ParametrosPortico pLibre = p;
    pLibre.u0 = 0.02;
    pLibre.v0 = 0.15;
    Resultados rLibre = resolver_duhamel(pLibre, {}, {1.0, 0.005, Metodo::Trapecio});
    verificar(fabs(rLibre.datos.front().u - 0.02) < 1e-12, "Condicion inicial u(0) = u0");
    verificar(fabs(rLibre.datos.front().v - 0.15) < 1e-12, "Condicion inicial v(0) = v0");

    cout << "\nTotal pruebas superadas: " << pasadas << "/" << pasadas << "\n";
    return 0;
}
