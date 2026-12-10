# Análisis Dinámico de Pórtico de 1 Nivel — Integral de Duhamel (C++17 + HTML5)

**Curso:** IC-284 Programación Digital — Ingeniería Civil (UNSCH)  
**Estándar:** ISO C++17 (inspirado en el analizador de descenso recursivo del Cap. 6 de *PPP 2.ª ed.* de Bjarne Stroustrup) + Consola Web Interactiva 100% Offline (`Portico_Duhamel_IC284.html`).

## Contenido del Paquete
- `Portico_Duhamel_IC284.html`: Aplicación web interactiva y dinámica (100% offline, sin dependencias externas) con simulador animado del pórtico 2D, analizador de expresiones por tramos $F(t)$, integración numérica de Duhamel (Trapecio y Simpson 1/3), detección exacta de saltos de carga ($t^-$ vs $t^+$), propiedades dinámicas, comparador numérico, tabla de resultados exportable a CSV y visor de arquitectura C++17.
- `include/Portico.h`: Encabezado oficial de estructuras y motor de cálculo.
- `src/Portico.cpp`: Implementación completa del intérprete matemático de descenso recursivo, propiedades dinámicas, solver incremental de Duhamel libre de desbordamiento exponencial y exportación CSV.
- `src/main.cpp`: Ejecutable de consola en C++17.
- `tests/pruebas_portico.cpp`: 11 pruebas unitarias verificadas (analizador, propiedades, exactitud analítica de Duhamel, saltos de aceleración $\Delta a = \Delta F / m$ y condiciones iniciales).
- `resultados/resultados_pulso_rectangular.csv`: Salida CSV generada por el binario compilado en C++17.
- `Portico_Duhamel.cbp` y `Makefile`: Archivos de proyecto para Code::Blocks y GCC/MinGW.

## Compilación rápida
```bash
make test   # Compila y ejecuta las 11 pruebas unitarias
make        # Compila el ejecutable principal ./portico_duhamel
```
