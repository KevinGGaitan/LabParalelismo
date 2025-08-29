/*#######################################################################################
 #* Fecha: 15/08/25
 #* Autor: Kevin Garay
 #* Tema:  Distribuidos
 #* 	- Programa Multiplicación de Matrices algoritmo clásico
 #* 	- Paralelismo con OpenMP
######################################################################################*/

/***************************************************************************************
 * Este programa multiplica dos matrices de tamaño NxN utilizando OpenMP para paralelizar
 * el proceso. Se inicializan las matrices con números aleatorios y se imprime el tiempo
 * que toma realizar la multiplicación.
 ***************************************************************************************/

// Librerías necesarias
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <omp.h>

// Definición structuras
struct timeval inicio, fin;

// Prototipos de funciones
void InicioMuestra();
void FinMuestra();
void impMatrix(double *matrix, int D);
void iniMatrix(double *m1, double *m2, int D);
void multiMatrix(double *mA, double *mB, double *mC, int D);


/*-----------------------------------------------------------------------------
 Función: int main(int argc, char *argv[])
 Descripción:
   - Punto de entrada del programa.
   - Verifica argumentos de línea de comandos para tamaño de matriz y número de hilos.
   - Inicializa matrices, las llena con valores aleatorios, y realiza la multiplicación.
   - Imprime el tiempo que toma la multiplicación y muestra las matrices.
 Entrada:
   - int argc: número de argumentos.
   - char *argv[]: arreglo de argumentos (tamaño de matriz y número de hilos).
 Salida: 0 si todo sale bien, o termina el programa si hay error en los argumentos. */
int main(int argc, char *argv[])
{
  //Lee argumentos de entrada: tamaño de la matriz (N) y número de hilos (TH).
  if (argc < 3)
  {
    printf("\n Use: $./mmclasicaOpenMP SIZE Hilos \n\n");
    exit(0);
  }

  // Convierte argumentos a enteros.
  int N = atoi(argv[1]); // Tamaño de la matriz (N x N)
  int TH = atoi(argv[2]); // Número de hilos

  //reserva memoria dinámica para matrices A, B y C.
  double *matrixA = (double *)calloc(N * N, sizeof(double));
  double *matrixB = (double *)calloc(N * N, sizeof(double));
  double *matrixC = (double *)calloc(N * N, sizeof(double));
  srand(time(NULL));// Inicializa la semilla para números aleatorios

  omp_set_num_threads(TH);// Establece el número de hilos para OpenMP

  iniMatrix(matrixA, matrixB, N); // Inicializa matrices A y B con valores aleatorios.

  //Imprime A y B (si N < 9).
  impMatrix(matrixA, N);
  impMatrix(matrixB, N);
 
  // Mide el tiempo de multiplicación
  InicioMuestra();
  multiMatrix(matrixA, matrixB, matrixC, N);
  FinMuestra();
 
  //Imprime matriz resultado C (si N < 9).
  impMatrix(matrixC, N);

  /*Liberación de Memoria*/
  free(matrixA);
  free(matrixB);
  free(matrixC);

  return 0;
}

// Funciones

/*-----------------------------------------------------------------------------
 Función: void InicioMuestra()
 Descripción:
   - Marca el tiempo de inicio de la medición de rendimiento del algoritmo.
   - Utiliza la función gettimeofday para registrar segundos y microsegundos.
 Entrada: Ninguna
 Salida: Ninguna                                                            */
void InicioMuestra() { gettimeofday(&inicio, (void *)0); }

/*-----------------------------------------------------------------------------
 Función: void FinMuestra()
 Descripción:
   - Marca el tiempo final de la ejecución y calcula el tiempo total transcurrido
     desde que se llamó a InicioMuestra.
   - Convierte el tiempo a microsegundos y lo imprime en pantalla.
 Entrada: Ninguna
 Salida: Tiempo transcurrido (impreso en microsegundos).                     */
void FinMuestra()
{
  gettimeofday(&fin, (void *)0);
  fin.tv_usec -= inicio.tv_usec;
  fin.tv_sec -= inicio.tv_sec;
  double tiempo = (double)(fin.tv_sec * 1000000 + fin.tv_usec);
  printf("%9.0f \n", tiempo);
}

/*-----------------------------------------------------------------------------
 Función: void impMatrix(double *matrix, int D)
 Descripción:
   - Imprime en consola el contenido de una matriz cuadrada.
   - Solo imprime matrices de tamaño menor que 9 (para no saturar la salida).
   - Formatea la impresión con dos decimales por valor.
 Entrada:
   - double *matrix: apuntador a la matriz (arreglo lineal).
   - int D: dimensión de la matriz (N x N).
 Salida: Muestra la matriz en pantalla.                                       */
void impMatrix(double *matrix, int D)
{
  printf("\n");
  if (D < 9) // Solo imprime matrices pequeñas para evitar saturación
  {
    for (int i = 0; i < D * D; i++)
    {
      if (i % D == 0)
        printf("\n");
      printf("%.2f ", matrix[i]); // imprime 2 decimales
    }
    printf("\n**-----------------------------**\n");
  }
}

/*-----------------------------------------------------------------------------
 Función: void iniMatrix(double *m1, double *m2, int D)
 Descripción:
   - Inicializa dos matrices cuadradas con números aleatorios tipo double.
   - Cada elemento es un número entre 0 y 100 (entero aleatorio + fracción).
 Entrada:
   - double *m1: apuntador a la primera matriz.
   - double *m2: apuntador a la segunda matriz.
   - int D: dimensión de las matrices (N x N).
 Salida: Modifica directamente m1 y m2 llenándolas con valores aleatorios.   */
void iniMatrix(double *m1, double *m2, int D)
{
  for (int i = 0; i < D * D; i++, m1++, m2++)
  {
    *m1 = (double)(rand() % 100) +
          (double)rand() / RAND_MAX; // Numero double entre 0 y 100
    *m2 = (double)(rand() % 100) +
          (double)rand() / RAND_MAX; // numero double entre 0 y 100
  }
}

/*-----------------------------------------------------------------------------
 Función: void multiMatrix(double *mA, double *mB, double *mC, int D)
 Descripción:
   - Realiza la multiplicación de dos matrices cuadradas (A x B = C).
   - Usa tres bucles anidados para recorrer filas de A y columnas de B.
   - Está paralelizado con OpenMP:
        - La región paralela crea múltiples hilos.
        - La directiva #pragma omp for distribuye las iteraciones del bucle
          externo entre los hilos disponibles.
 Entrada:
   - double *mA: matriz A.
   - double *mB: matriz B.
   - double *mC: matriz resultado C.
   - int D: dimensión de las matrices (N x N).
 Salida: Matriz C con el resultado de A x B.                                 */
void multiMatrix(double *mA, double *mB, double *mC, int D)
{
  double Suma, *pA, *pB;
#pragma omp parallel// Inicia región paralela
  {
#pragma omp for private(Suma, pA, pB)// Distribuye iteraciones del bucle externo entre hilos
    for (int i = 0; i < D; i++)// Recorre filas de la matriz A
    {
      for (int j = 0; j < D; j++)// Recorre columnas de la matriz B
      {
        pA = mA + i * D;// Apunta al inicio de la fila i de A
        pB = mB + (j * D);// Apunta al inicio de la columna j de B
        Suma = 0.0;
        // Multiplica fila i de A por columna j de B
        for (int k = 0; k < D; k++, pA++, pB += D)
        {
          Suma += *pA * *pB;// Multiplica elemento A[i][k] por B[k][j]
        }
        // Almacena el resultado en la matriz C
        mC[i * D + j] = Suma;
      }
    }
  }
}
