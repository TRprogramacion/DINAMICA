CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude

all: portico_duhamel

portico_duhamel: src/Portico.cpp src/main.cpp include/Portico.h
	$(CXX) $(CXXFLAGS) src/Portico.cpp src/main.cpp -o portico_duhamel

test: src/Portico.cpp tests/pruebas_portico.cpp include/Portico.h
	$(CXX) $(CXXFLAGS) src/Portico.cpp tests/pruebas_portico.cpp -o pruebas_portico
	./pruebas_portico

clean:
	rm -f portico_duhamel pruebas_portico resultados_portico.csv

.PHONY: all test clean
