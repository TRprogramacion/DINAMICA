#include "Portico.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <cctype>
#include <algorithm>
#include <limits>
#include <stdexcept>

using namespace std;

// ============================================================
// 1. INTERPRETE MATEMATICO - descenso recursivo.
// Inspirado en la calculadora del capitulo 6 de PPP (2a ed.).
// expresion = termino { (+|-) termino }
// termino   = unario { (*|/) unario }
// unario    = (+|-) unario | potencia
// potencia  = primario [ ^ unario ]    (asociacion a la derecha)
// primario  = numero | t | pi | e | (expresion) | funcion(expresion)
// ============================================================
namespace {
using Funcion = function<double(double)>;

constexpr double EPS_TIEMPO = 1e-12;

double finito(double x, const string& contexto) {
    if (!isfinite(x)) throw runtime_error("Resultado no finito: " + contexto);
    return x;
}

class Analizador {
    const string& s;
    size_t pos;
    int profundidad;
    void espacios() {
        while (pos < s.size() && isspace(static_cast<unsigned char>(s[pos]))) ++pos;
    }
    bool tomar(char c) {
        espacios();
        if (pos < s.size() && s[pos] == c) { ++pos; return true; }
        return false;
    }
    void exigir(char c) {
        if (!tomar(c)) fallo(string("Se esperaba '") + c + "'.");
    }
    void fallo(const string& mensaje) const {
        throw runtime_error("Ecuacion, posicion " + to_string(pos + 1) + ": " + mensaje);
    }
    Funcion expresion() {
        Funcion a = termino();
        while (true) {
            if (tomar('+')) {
                Funcion b = termino();
                a = [a, b](double t) { return finito(a(t) + b(t), "suma"); };
            } else if (tomar('-')) {
                Funcion b = termino();
                a = [a, b](double t) { return finito(a(t) - b(t), "resta"); };
            } else return a;
        }
    }
    Funcion termino() {
        Funcion a = unario();
        while (true) {
            if (tomar('*')) {
                Funcion b = unario();
                a = [a, b](double t) { return finito(a(t) * b(t), "producto"); };
            } else if (tomar('/')) {
                Funcion b = unario();
                a = [a, b](double t) {
                    double divisor = b(t);
                    if (divisor == 0.0) throw runtime_error("Division entre cero.");
                    return finito(a(t) / divisor, "division");
                };
            } else return a;
        }
    }
    Funcion unario() {
        if (++profundidad > 80) fallo("Expresion demasiado anidada.");
        Funcion a;
        if (tomar('+')) a = unario();
        else if (tomar('-')) {
            Funcion b = unario();
            a = [b](double t) { return -b(t); };
        } else a = potencia();
        --profundidad;
        return a;
    }
    Funcion potencia() {
        Funcion a = primario();
        if (tomar('^')) {
            Funcion b = unario();
            return [a, b](double t) { return finito(pow(a(t), b(t)), "potencia"); };
        }
        return a;
    }
    Funcion primario() {
        espacios();
        if (pos >= s.size()) fallo("Final inesperado de la expresion.");

        if (tomar('(')) {
            Funcion f = expresion();
            exigir(')');
            return f;
        }

        unsigned char ch = static_cast<unsigned char>(s[pos]);
        if (isdigit(ch) || s[pos] == '.') {
            const char* inicio = s.c_str() + pos;
            char* fin = nullptr;
            double valor = strtod(inicio, &fin);
            if (fin == inicio || !isfinite(valor)) fallo("Numero invalido.");
            pos = static_cast<size_t>(fin - s.c_str());
            return [valor](double) { return valor; };
        }

        if (isalpha(ch) || s[pos] == '_') {
            size_t inicio = pos;
            while (pos < s.size() && (isalnum(static_cast<unsigned char>(s[pos])) || s[pos] == '_')) {
                ++pos;
            }
            string id = s.substr(inicio, pos - inicio);
            string idLower = id;
            transform(idLower.begin(), idLower.end(), idLower.begin(),
                      [](unsigned char c) { return static_cast<char>(tolower(c)); });

            if (tomar('(')) {
                Funcion arg = expresion();
                exigir(')');
                if (idLower == "sin" || idLower == "sen")
                    return [arg](double t) { return finito(sin(arg(t)), "sin"); };
                if (idLower == "cos")
                    return [arg](double t) { return finito(cos(arg(t)), "cos"); };
                if (idLower == "tan")
                    return [arg](double t) { return finito(tan(arg(t)), "tan"); };
                if (idLower == "asin")
                    return [arg](double t) { return finito(asin(arg(t)), "asin"); };
                if (idLower == "acos")
                    return [arg](double t) { return finito(acos(arg(t)), "acos"); };
                if (idLower == "atan")
                    return [arg](double t) { return finito(atan(arg(t)), "atan"); };
                if (idLower == "sinh")
                    return [arg](double t) { return finito(sinh(arg(t)), "sinh"); };
                if (idLower == "cosh")
                    return [arg](double t) { return finito(cosh(arg(t)), "cosh"); };
                if (idLower == "tanh")
                    return [arg](double t) { return finito(tanh(arg(t)), "tanh"); };
                if (idLower == "exp")
                    return [arg](double t) { return finito(exp(arg(t)), "exp"); };
                if (idLower == "ln" || idLower == "log")
                    return [arg](double t) {
                        double x = arg(t);
                        if (x <= 0.0) throw runtime_error("Logaritmo de valor no positivo.");
                        return finito(log(x), "ln");
                    };
                if (idLower == "log10")
                    return [arg](double t) {
                        double x = arg(t);
                        if (x <= 0.0) throw runtime_error("Log10 de valor no positivo.");
                        return finito(log10(x), "log10");
                    };
                if (idLower == "sqrt")
                    return [arg](double t) {
                        double x = arg(t);
                        if (x < 0.0) throw runtime_error("Raiz cuadrada de valor negativo.");
                        return finito(sqrt(x), "sqrt");
                    };
                if (idLower == "abs" || idLower == "fabs")
                    return [arg](double t) { return finito(fabs(arg(t)), "abs"); };
                fallo("Funcion desconocida '" + id + "'.");
            }

            if (idLower == "t") return [](double t) { return t; };
            if (idLower == "pi") return [](double) { return pi; };
            if (idLower == "e") return [](double) { return exp(1.0); };
            fallo("Identificador desconocido '" + id + "'.");
        }

        fallo(string("Caracter inesperado '") + s[pos] + "'.");
        return [](double) { return 0.0; };
    }

public:
    explicit Analizador(const string& texto) : s(texto), pos(0), profundidad(0) {}
    Funcion compilar() {
        Funcion f = expresion();
        espacios();
        if (pos < s.size()) fallo(string("Caracter sobrante '") + s[pos] + "'.");
        return f;
    }
};

Estado respuesta_homogenea(const ParametrosPortico& p, const PropiedadesDinamicas& d, double t) {
    double dec = exp(-d.lambda * t);
    double cs = cos(d.wd * t);
    double sn = sin(d.wd * t);
    double B = (p.v0 + d.lambda * p.u0) / d.wd;
    double uh = dec * (p.u0 * cs + B * sn);
    double vh = dec * (p.v0 * cs - ((d.lambda * p.v0 + d.wn * d.wn * p.u0) / d.wd) * sn);
    return {uh, vh};
}

double evaluar_fuerza_en(const vector<Tramo>& carga, double t, bool izquierda) {
    for (const auto& tr : carga) {
        if (izquierda) {
            if (t > tr.inicio + EPS_TIEMPO && t <= tr.fin + EPS_TIEMPO) {
                return tr.fuerza.evaluar(t);
            }
        } else {
            if (t >= tr.inicio - EPS_TIEMPO && t < tr.fin - EPS_TIEMPO) {
                return tr.fuerza.evaluar(t);
            }
        }
    }
    // Si t == 0 y se evalua por la izquierda, o si cae exactamente en el extremo final sin tramo posterior
    if (izquierda) {
        for (const auto& tr : carga) {
            if (fabs(t - tr.fin) <= EPS_TIEMPO) return tr.fuerza.evaluar(t);
        }
    }
    return 0.0;
}

Muestra construir_muestra(const ParametrosPortico& p, const PropiedadesDinamicas& d,
                          double t, double F, double A_tilde, double B_tilde, bool izquierda) {
    Estado hom = respuesta_homogenea(p, d, t);
    double cs = cos(d.wd * t);
    double sn = sin(d.wd * t);
    double uf = (A_tilde * sn - B_tilde * cs) / (p.m * d.wd);
    double vf = (A_tilde * cs + B_tilde * sn) / p.m - d.lambda * uf;
    double u = hom.u + uf;
    double v = hom.v + vf;
    double a = (F - d.c * v - d.k * u) / p.m;
    double deriva = u / p.h;
    return {t, F, hom.u, uf, u, hom.v, vf, v, a, deriva, izquierda};
}

void actualizar_pico(Pico& pico, double valor, double t, bool izquierda) {
    if (fabs(valor) > fabs(pico.valor)) {
        pico = {valor, t, izquierda};
    }
}

} // namespace

// ============================================================
// 2. CLASE EXPRESION
// ============================================================
Expresion::Expresion(const string& texto) : fuente(texto) {
    Analizador parser(fuente);
    funcion = parser.compilar();
}

double Expresion::evaluar(double t) const {
    return funcion(t);
}

const string& Expresion::texto() const {
    return fuente;
}

// ============================================================
// 3. MOTOR DE CALCULO ESTRUCTURAL Y DUHAMEL
// ============================================================
PropiedadesDinamicas calcular_propiedades(const ParametrosPortico& p) {
    if (p.h <= 0.0 || p.b <= 0.0 || p.d <= 0.0 || p.E <= 0.0 || p.m <= 0.0) {
        throw invalid_argument("Geometria (h, b, d), modulo E y masa m deben ser positivos.");
    }
    if (p.zeta < 0.0 || p.zeta >= 1.0) {
        throw invalid_argument("La razon de amortiguamiento zeta debe estar en [0, 1).");
    }

    PropiedadesDinamicas d{};
    d.I = (p.b * p.d * p.d * p.d) / 12.0;
    // Dos columnas identicas empotradas en base y viga rigida: k = 2 * (12*E*I / h^3)
    d.k = (24.0 * p.E * d.I) / (p.h * p.h * p.h);
    d.wn = sqrt(d.k / p.m);
    d.fn = d.wn / (2.0 * pi);
    d.Tn = (2.0 * pi) / d.wn;
    d.ccr = 2.0 * p.m * d.wn;
    d.c = p.zeta * d.ccr;
    d.lambda = p.zeta * d.wn;
    d.wd = d.wn * sqrt(1.0 - p.zeta * p.zeta);
    d.fd = d.wd / (2.0 * pi);
    d.Td = (2.0 * pi) / d.wd;
    d.delta = (2.0 * pi * p.zeta) / sqrt(1.0 - p.zeta * p.zeta);
    return d;
}

void validar_carga(const vector<Tramo>& carga) {
    for (size_t i = 0; i < carga.size(); ++i) {
        if (carga[i].inicio < -EPS_TIEMPO) {
            throw invalid_argument("El inicio de cada tramo debe ser >= 0.");
        }
        if (carga[i].fin <= carga[i].inicio + EPS_TIEMPO) {
            throw invalid_argument("En cada tramo debe cumplirse inicio < fin.");
        }
        if (i > 0 && carga[i].inicio < carga[i - 1].fin - EPS_TIEMPO) {
            throw invalid_argument("Los tramos de carga deben estar ordenados sin solapamiento.");
        }
    }
}

Resultados resolver_duhamel(const ParametrosPortico& p,
                            const vector<Tramo>& carga,
                            const Configuracion& conf) {
    if (conf.tf <= 0.0 || conf.dt <= 0.0) {
        throw invalid_argument("tf y dt deben ser positivos.");
    }
    validar_carga(carga);
    PropiedadesDinamicas d = calcular_propiedades(p);

    // Recopilar todos los instantes de malla y fronteras de tramos dentro de [0, tf]
    vector<double> tiempos;
    int nPasos = static_cast<int>(ceil(conf.tf / conf.dt));
    tiempos.reserve(static_cast<size_t>(nPasos) + carga.size() * 2 + 4);
    for (int i = 0; i <= nPasos; ++i) {
        double t = min(i * conf.dt, conf.tf);
        tiempos.push_back(t);
    }
    for (const auto& tr : carga) {
        if (tr.inicio >= 0.0 && tr.inicio <= conf.tf) tiempos.push_back(tr.inicio);
        if (tr.fin >= 0.0 && tr.fin <= conf.tf) tiempos.push_back(tr.fin);
    }
    sort(tiempos.begin(), tiempos.end());

    // Eliminar duplicados dentro de EPS_TIEMPO
    vector<double> malla;
    for (double t : tiempos) {
        if (malla.empty() || fabs(t - malla.back()) > 1e-9) {
            malla.push_back(t);
        }
    }

    Resultados res{};
    res.uMax = {0.0, 0.0, false};
    res.vMax = {0.0, 0.0, false};
    res.aMax = {0.0, 0.0, false};
    res.derivaMax = {0.0, 0.0, false};

    double A_tilde = 0.0;
    double B_tilde = 0.0;

    // Instante inicial t = 0+
    double F0 = evaluar_fuerza_en(carga, 0.0, false);
    Muestra m0 = construir_muestra(p, d, 0.0, F0, A_tilde, B_tilde, false);
    res.datos.push_back(m0);
    actualizar_pico(res.uMax, m0.u, m0.t, m0.izquierda);
    actualizar_pico(res.vMax, m0.v, m0.t, m0.izquierda);
    actualizar_pico(res.aMax, m0.a, m0.t, m0.izquierda);
    actualizar_pico(res.derivaMax, m0.deriva, m0.t, m0.izquierda);

    for (size_t i = 0; i + 1 < malla.size(); ++i) {
        double t0 = malla[i];
        double t1 = malla[i + 1];
        double h = t1 - t0;
        double e_full = exp(-d.lambda * h);

        double F_a = evaluar_fuerza_en(carga, t0, false); // limite derecho en t0
        double F_b = evaluar_fuerza_en(carga, t1, true);  // limite izquierdo en t1

        double gA0 = F_a * e_full * cos(d.wd * t0);
        double gB0 = F_a * e_full * sin(d.wd * t0);
        double gA1 = F_b * cos(d.wd * t1);
        double gB1 = F_b * sin(d.wd * t1);

        double dA = 0.0;
        double dB = 0.0;
        if (conf.metodo == Metodo::Trapecio) {
            dA = 0.5 * h * (gA0 + gA1);
            dB = 0.5 * h * (gB0 + gB1);
        } else {
            double tm = 0.5 * (t0 + t1);
            double e_half = exp(-d.lambda * 0.5 * h);
            double F_m = evaluar_fuerza_en(carga, tm, false);
            double gAm = F_m * e_half * cos(d.wd * tm);
            double gBm = F_m * e_half * sin(d.wd * tm);
            dA = (h / 6.0) * (gA0 + 4.0 * gAm + gA1);
            dB = (h / 6.0) * (gB0 + 4.0 * gBm + gB1);
        }

        A_tilde = e_full * A_tilde + dA;
        B_tilde = e_full * B_tilde + dB;

        double F_right = (i + 2 < malla.size()) ? evaluar_fuerza_en(carga, t1, false) : F_b;
        bool haySalto = (i + 2 < malla.size()) && (fabs(F_right - F_b) > 1e-9);

        if (haySalto) {
            // Registrar limite izquierdo (t1-)
            Muestra mIzq = construir_muestra(p, d, t1, F_b, A_tilde, B_tilde, true);
            res.datos.push_back(mIzq);
            actualizar_pico(res.uMax, mIzq.u, mIzq.t, mIzq.izquierda);
            actualizar_pico(res.vMax, mIzq.v, mIzq.t, mIzq.izquierda);
            actualizar_pico(res.aMax, mIzq.a, mIzq.t, mIzq.izquierda);
            actualizar_pico(res.derivaMax, mIzq.deriva, mIzq.t, mIzq.izquierda);

            // Registrar limite derecho (t1+)
            Muestra mDer = construir_muestra(p, d, t1, F_right, A_tilde, B_tilde, false);
            res.datos.push_back(mDer);
            actualizar_pico(res.uMax, mDer.u, mDer.t, mDer.izquierda);
            actualizar_pico(res.vMax, mDer.v, mDer.t, mDer.izquierda);
            actualizar_pico(res.aMax, mDer.a, mDer.t, mDer.izquierda);
            actualizar_pico(res.derivaMax, mDer.deriva, mDer.t, mDer.izquierda);
        } else {
            Muestra m = construir_muestra(p, d, t1, F_b, A_tilde, B_tilde, false);
            res.datos.push_back(m);
            actualizar_pico(res.uMax, m.u, m.t, m.izquierda);
            actualizar_pico(res.vMax, m.v, m.t, m.izquierda);
            actualizar_pico(res.aMax, m.a, m.t, m.izquierda);
            actualizar_pico(res.derivaMax, m.deriva, m.t, m.izquierda);
        }
    }

    return res;
}

// ============================================================
// 4. SALIDA POR CONSOLA Y EXPORTACION CSV
// ============================================================
void mostrar_propiedades(const ParametrosPortico& p, const PropiedadesDinamicas& d) {
    cout << fixed << setprecision(6);
    cout << "\n============================================================\n";
    cout << " PROPIEDADES DINAMICAS DEL PORTICO (1 NIVEL, VIGA RIGIDA)\n";
    cout << "============================================================\n";
    cout << " Altura h        = " << p.h << " m | Seccion b x d = " << p.b << " x " << p.d << " m\n";
    cout << " Inercia I       = " << scientific << setprecision(6) << d.I << " m^4\n";
    cout << " Rigidez k       = " << fixed << setprecision(2) << d.k << " N/m\n";
    cout << " Frec. nat. wn   = " << setprecision(6) << d.wn << " rad/s (fn = " << d.fn << " Hz, Tn = " << d.Tn << " s)\n";
    cout << " Amort. crit ccr = " << setprecision(2) << d.ccr << " N*s/m | c = " << d.c << " N*s/m\n";
    cout << " Decaimiento lam = " << setprecision(6) << d.lambda << " 1/s\n";
    cout << " Frec. amor. wd  = " << d.wd << " rad/s (fd = " << d.fd << " Hz, Td = " << d.Td << " s)\n";
    cout << " Decr. log delta = " << d.delta << "\n";
}

void mostrar_formulas(const ParametrosPortico& p,
                      const PropiedadesDinamicas& d,
                      const vector<Tramo>& carga,
                      const Configuracion& conf) {
    cout << "\n============================================================\n";
    cout << " FORMULAS APLICADAS (INTEGRAL DE DUHAMEL)\n";
    cout << "============================================================\n";
    cout << " Ecuacion: " << p.m << "*u'' + " << d.c << "*u' + " << d.k << "*u = F(t)\n";
    cout << " Metodo numerico: " << (conf.metodo == Metodo::Simpson ? "Simpson 1/3" : "Trapecio")
         << " | tf = " << conf.tf << " s | dt = " << conf.dt << " s\n";
    cout << " Tramos de carga F(t):\n";
    for (size_t i = 0; i < carga.size(); ++i) {
        cout << "   [" << carga[i].inicio << ", " << carga[i].fin << "] s : F(t) = "
             << carga[i].fuerza.texto() << "\n";
    }
}

void mostrar_maximos(const Resultados& r) {
    auto etiqueta = [](bool izq) { return izq ? " (t-)" : " (t+)"; };
    cout << "\n============================================================\n";
    cout << " VALORES EXTREMOS (PICOS)\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(6);
    cout << " |u|_max      = " << r.uMax.valor << " m       en t = " << r.uMax.t << " s" << etiqueta(r.uMax.izquierda) << "\n";
    cout << " |v|_max      = " << r.vMax.valor << " m/s     en t = " << r.vMax.t << " s" << etiqueta(r.vMax.izquierda) << "\n";
    cout << " |a|_max      = " << r.aMax.valor << " m/s^2   en t = " << r.aMax.t << " s" << etiqueta(r.aMax.izquierda) << "\n";
    cout << " |deriva|_max = " << r.derivaMax.valor << "         en t = " << r.derivaMax.t << " s" << etiqueta(r.derivaMax.izquierda) << "\n";
}

void exportar_resultados(const Resultados& r) {
    ofstream archivo("resultados_portico.csv");
    if (!archivo) throw runtime_error("No se pudo crear resultados_portico.csv");
    archivo << "t,limite,F,uh,uf,u,vh,vf,v,a,deriva\n";
    archivo << fixed << setprecision(8);
    for (const auto& m : r.datos) {
        archivo << m.t << "," << (m.izquierda ? "t-" : "t+") << ","
                << m.F << "," << m.uh << "," << m.uf << "," << m.u << ","
                << m.vh << "," << m.vf << "," << m.v << "," << m.a << "," << m.deriva << "\n";
    }
    cout << "\n Archivo exportado: resultados_portico.csv (" << r.datos.size() << " muestras).\n";
}
