#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 500000
#define ARISTAS_POR_NODO 20
#define INF -1

void bfs_mpi_lista(int* ptr_filas, int* columnas, int inicio, int rank, int size) {
    int* distancias = (int*)malloc(N * sizeof(int));
    int* siguiente_frente = (int*)malloc(N * sizeof(int));
    int* frente_local = (int*)malloc(N * sizeof(int));

    for (int i = 0; i < N; i++) distancias[i] = INF;
    if (rank == 0) distancias[inicio] = 0;

    MPI_Bcast(distancias, N, MPI_INT, 0, MPI_COMM_WORLD);

    int nivel = 0;
    int continuan_cambios = 1;
    double t_inicio = MPI_Wtime();
    double t_comunicacion = 0;
    double t_computo = 0;

    while (continuan_cambios) {
        continuan_cambios = 0;

        double t_comp_local = MPI_Wtime();
        for (int i = 0; i < N; i++) {
            siguiente_frente[i] = INF;
            frente_local[i] = INF;
        }

        // Distribución Round-Robin de nodos
        for (int u = rank; u < N; u += size) {
            if (distancias[u] == nivel) {
                int inicio_aristas = ptr_filas[u];
                int fin_aristas = ptr_filas[u + 1];

                for (int i = inicio_aristas; i < fin_aristas; i++) {
                    int v = columnas[i];
                    if (distancias[v] == INF) {
                        frente_local[v] = nivel + 1;
                    }
                }
            }
        }
        t_computo += MPI_Wtime() - t_comp_local;

        double t_comm_local = MPI_Wtime();
        MPI_Allreduce(frente_local, siguiente_frente, N, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
        t_comunicacion += MPI_Wtime() - t_comm_local;

        t_comp_local = MPI_Wtime();
        int cambio_local = 0;
        for (int i = 0; i < N; i++) {
            if (siguiente_frente[i] != INF && distancias[i] == INF) {
                distancias[i] = siguiente_frente[i];
                cambio_local = 1;
            }
        }
        t_computo += MPI_Wtime() - t_comp_local;

        MPI_Allreduce(&cambio_local, &continuan_cambios, 1, MPI_INT, MPI_LOR, MPI_COMM_WORLD);
        nivel++;
    }

    double t_fin = MPI_Wtime();
    double tiempo_total = t_fin - t_inicio;

    if (rank == 0) {
        int alcanzables = 0;
        for (int i = 0; i < N; i++) {
            if (distancias[i] != INF) alcanzables++;
        }

        printf("\n╔══════════════════════════════════════════════════════╗\n");
        printf("║              BFS MPI - RESULTADOS                     ║\n");
        printf("╚══════════════════════════════════════════════════════╝\n");
        printf("Procesos MPI: %d\n", size);
        printf("Nodos del grafo: %d\n", N);
        printf("Aristas totales: %d\n", N * ARISTAS_POR_NODO);
        printf("Niveles BFS: %d\n", nivel - 1);
        printf("Nodos alcanzables: %d/%d (%.1f%%)\n", alcanzables, N, 100.0*alcanzables/N);
        printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
        printf("Tiempo TOTAL: %.4f segundos\n", tiempo_total);
        printf("Tiempo CÓMPUTO: %.4f segundos (%.1f%%)\n", t_computo, 100*t_computo/tiempo_total);
        printf("Tiempo COMUNICACIÓN: %.4f segundos (%.1f%%)\n", t_comunicacion, 100*t_comunicacion/tiempo_total);
        printf("╚══════════════════════════════════════════════════════╝\n\n");
    }

    free(distancias);
    free(siguiente_frente);
    free(frente_local);
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("\n═══════════════════════════════════════════════════════\n");
        printf("  BFS PARALELO MPI\n");
        printf("═══════════════════════════════════════════════════════\n");
        printf("Inicializando grafo de %d nodos...\n", N);
    }

    // Generar grafo
    int* ptr_filas = (int*)malloc((N + 1) * sizeof(int));
    int* columnas = (int*)malloc(N * ARISTAS_POR_NODO * sizeof(int));

    srand(42);  // Semilla fija
    int cont_columnas = 0;
    for (int i = 0; i < N; i++) {
        ptr_filas[i] = cont_columnas;
        for (int j = 0; j < ARISTAS_POR_NODO; j++) {
            int vecino;
            do {
                vecino = (i + rand() % 500) % N;
            } while (vecino == i);
            columnas[cont_columnas++] = vecino;
        }
    }
    ptr_filas[N] = cont_columnas;

    if (rank == 0) {
        printf("Grafo generado: %d aristas\n", cont_columnas);
        printf("Iniciando BFS desde nodo 0...\n\n");
    }

    bfs_mpi_lista(ptr_filas, columnas, 0, rank, size);

    free(ptr_filas);
    free(columnas);

    MPI_Finalize();
    return 0;
}
