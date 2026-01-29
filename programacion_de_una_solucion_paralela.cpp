//Suma de arreglos en paralelo con OpenMP
//Carolina Gómez Fernández
//A01305369

//#include "pch.h"  // Se comenta pch.h porque no es necesario si el proyecto no usa precompiled headers
#include <iostream> // Biblioteca estándar para entrada y salida
#include <omp.h>	// Biblioteca de OpenMP usada para la programación paralela
using namespace std;

// Declaración de las constantes
#define N 1000  // Tamaño de los arreglos
#define CHUNK 100 // Tamaño del bloque de iteraciones asignado a cada hilo
#define SHOW 10 // Cantidad de elementos a mostrar

//Función que imprime los elementos del arreglo o vector
void imprimirVector(int *d) {
	for (int i = 0; i < SHOW; i++) {
		cout << d[i] << " - ";
	}
	cout << endl;
}

// FUNCIÓN PRINCIPAL
int main(){
	cout << " Suma de arreglos (vectores) en paralelo" << endl;

	// Verificación de soporte OpenMP en tiempo de compilación
	#ifdef _OPENMP
		cout << "OpenMP disponible. Max threads: " << omp_get_max_threads() << endl;
	#else
		cout << "OpenMP NO disponible (compilado sin soporte OpenMP)." << endl;
	#endif

	// Declaración de los vectores de tipo int
	// a y b: arreglos de entrada
	// c: arreglo resultado de la suma
	int a[N], b[N], c[N];

	// Variable índice para los ciclos
	int i;
	
	// Inicializa los vectores a y b
	for (i = 0; i < N; i++) { 
		a[i] = i * 5;
		b[i] = (i + 10) * 3;
	}

	// Variable que define el tamaño de los bloques de trabajo
	int pedazos = CHUNK;

	// SECCIÓN PARALELA
	// Se paraleliza el ciclo for usando OpenMP
	// Cada hilo calcula un subconjunto de índices del arreglo
	#pragma omp parallel for default (none) shared (a,b,c, pedazos) schedule (static, pedazos) 

	for (i = 0; i < N; i++) {
		c[i] = a[i] + b[i];
	}

	// Impresión de los resultados
	cout << "Imprime los " << SHOW << " primeros elementos del vector a " << endl;
	imprimirVector(a);

	cout << "Imprime los " << SHOW << " primeros elementos del vector b " << endl;
	imprimirVector(b);

	cout << "Imprime los " << SHOW << " primeros elementos del vector c " << endl;
	imprimirVector(c);

	return 0;
}


