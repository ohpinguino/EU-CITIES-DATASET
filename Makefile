grafos_aed: main.o Grafo.o
	g++ -std=c++17 main.o Grafo.o -o grafos_aed

main.o: main.cpp grafo.h
	g++ -std=c++17 -c main.cpp

Grafo.o: Grafo.cpp grafo.h
	g++ -std=c++17 -c Grafo.cpp

clean:
	rm -f main.o Grafo.o grafos_aed
