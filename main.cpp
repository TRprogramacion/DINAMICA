#include "Portico.h"
#include <iostream>
#include <vector>
#include <string>
#include <exception>

using namespace std;

int main() {
    try {
        cout << "============================================================\n";
        cout << " ANALISIS DINAMICO DE PORTICO 1 NIVEL - INTEGRAL DE DUHAMEL\n";
        cout << " UNSCH - Ingenieria Civil | IC-284 Programacion Digital\n";
        cout << "============================================================\n\n";

        ParametrosPortico p{3.5, 0.35, 0.45, 2.4e10, 25000.0, 0.05, 0.0, 0.0};
        vector<Tramo> carga;
        carga.push_back({0.0, 0.4, Expresion("50000")});
        carga.push_back({0.4, 3.0, Expresion("0")});
        Configuracion conf{3.0, 0.005, Metodo::Simpson};

        PropiedadesDinamicas d = calcular_propiedades(p);
        mostrar_propiedades(p, d);
        mostrar_formulas(p, d, carga, conf);

        Resultados r = resolver_duhamel(p, carga, conf);
        mostrar_maximos(r);
        exportar_resultados(r);
        return 0;
    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
}
