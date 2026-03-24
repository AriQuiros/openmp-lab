#include <stdio.h>
#include <omp.h>
#include <time.h>
#include <stdlib.h>

int main()
{
    int i, j, k;
    srand(time(NULL));

    int n = 50;
    int vector__1[n][n], vector__2[n][n], vector__res[n][n], vector__res_sec[n][n];
    double inicio, fin, tiempo_paralelo, tiempo_secuencial;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            vector__1[i][j] = (rand() % 4) + 1;
            vector__2[i][j] = (rand() % 4) + 1;
            vector__res[i][j] = 0;
            vector__res_sec[i][j] = 0;
        }
    }

    // Multiplicacion secuencial
    inicio = omp_get_wtime();

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            int suma = 0;
            for(k = 0; k < n; k++)
            {
                suma += vector__1[i][k] * vector__2[k][j];
            }
            vector__res_sec[i][j] = suma;
        }
    }

    fin = omp_get_wtime();
    tiempo_secuencial = fin - inicio;

    // Multiplicacion paralela
    inicio = omp_get_wtime();

    #pragma omp parallel for private(j,k) shared(vector__1, vector__2, vector__res, n)
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            int suma = 0;
            for(k = 0; k < n; k++)
            {
                suma += vector__1[i][k] * vector__2[k][j];
            }
            vector__res[i][j] = suma;
        }
    }

    fin = omp_get_wtime();
    tiempo_paralelo = fin - inicio;

    printf("Tiempo secuencial: %f segundos\n", tiempo_secuencial);
    printf("Tiempo paralelo: %f segundos\n", tiempo_paralelo);

    if (tiempo_paralelo < tiempo_secuencial)
    {
        printf("La version paralela es mas rapida.\n");
    }
    else if (tiempo_secuencial < tiempo_paralelo)
    {
        printf("La version secuencial es mas rapida.\n");
    }
    else
    {
        printf("Ambas versiones tienen el mismo tiempo.\n");
    }

    return 0;
}