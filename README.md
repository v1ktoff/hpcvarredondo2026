# Parallel BFS with MPI

## Overview

This project implements a parallel Breadth-First Search (BFS) algorithm using MPI for distributed memory systems. The implementation follows the 1D vertex partitioning approach, distributing both graph data and computation across multiple MPI processes. It is designed for large-scale graphs with 500,000 nodes and 10 million edges.

## Repository Structure

```
.
├── bfs.c           # Main BFS implementation with MPI
├── benchmark.sh    # Slurm batch script for performance testing
├── README.md       # This file
└── test/           # Directory containing benchmark results
    ├── resultado_proc_1.txt
    ├── resultado_proc_2.txt
    ├── ...
    └── resultado_proc_20.txt
```

## Files

### bfs.c

Main source code file containing the parallel BFS implementation. It includes:

- Graph generation using CSR (Compressed Sparse Row) format
- MPI initialization and parallel BFS algorithm
- Performance measurement (total, computation, and communication times)
- Result reporting

Key components:
- `bfs_mpi_lista()`: Core parallel BFS function
- Round-robin vertex distribution across processes
- MPI collectives: `MPI_Bcast`, `MPI_Allreduce`
- Dynamic frontier management

### benchmark.sh

Slurm batch script for running performance benchmarks with different process counts.
## test/

Directory containing benchmark result files.
### README.md

This documentation file.

## Compilation

Compile the program using mpicc with optimization flags:

```bash
mpicc -O3 bfs.c -o bfs_mpi
```

## Graph Parameters

The graph is generated with the following fixed parameters:
- Number of nodes (N): 500,000
- Edges per node: 20
- Total edges: 10,000,000
- Random seed: 42 (fixed for reproducibility)
- Starting node for BFS: 0

## Local Execution

Run with a specific number of MPI processes:

```bash
mpirun -n 4 ./bfs_mpi
```

Example output:

```
================================================================
  BFS PARALELO MPI
================================================================
Inicializando grafo de 500000 nodos...
Grafo generado: 10000000 aristas
Iniciando BFS desde nodo 0...

================================================================
              BFS MPI - RESULTADOS                     
================================================================
Procesos MPI: 4
Nodos del grafo: 500000
Aristas totales: 10000000
Niveles BFS: 34
Nodos alcanzables: 500000/500000 (100.0%)
----------------------------------------------------------------
Tiempo TOTAL: 3.4567 segundos
Tiempo COMPUTO: 2.7654 segundos (80.0%)
Tiempo COMUNICACION: 0.6913 segundos (20.0%)
================================================================
```

## Cluster Execution with Slurm

Submit the benchmark job to the Slurm scheduler:

```bash
sbatch benchmark.sh
```

### Slurm Configuration

The benchmark script uses the following Slurm directives:

| Directive | Value | Description |
|-----------|-------|-------------|
| `--job-name` | bfs_bench | Job name |
| `--nodes` | 1-10 | Node range (min to max) |
| `--ntasks-per-node` | 2 | MPI tasks per node |
| `--array` | 1-20 | Job array indices |
| `--output` | logs/bfs_%A_%a.out | Output file pattern |

## Algorithm Details

### Graph Representation (CSR Format)

- `ptr_filas`: Array of size N+1 where `ptr_filas[i]` points to the start of node i's edges in the column array
- `columnas`: Array containing all neighbor IDs consecutively

### Parallel BFS Implementation

**Initialization:**
- Process 0 sets distance of start node to 0
- Distances array broadcast to all processes via `MPI_Bcast`

**Main Loop:**
Each iteration processes one BFS level:

1. Each process explores neighbors of its assigned nodes (round-robin: nodes at indices rank, rank+size, rank+2*size, ...)
2. Discovered nodes are stored in local frontier array
3. `MPI_Allreduce` (MPI_MAX operation) combines all local frontiers into a global frontier
4. Processes update distances for newly discovered nodes
5. `MPI_Allreduce` (MPI_LOR operation) checks if any updates occurred
6. Loop continues until no new nodes are discovered

**Performance Measurement:**
- `t_computo`: Time spent in computation (neighbor exploration, distance updates)
- `t_comunicacion`: Time spent in MPI communication (Allreduce operations)
- `tiempo_total`: Total wall-clock time

### Round-Robin Distribution

Process r handles nodes: r, r+size, r+2*size, ...

This provides automatic load balancing without requiring explicit graph partitioning.

## Performance Analysis

Expected scaling behavior:
- Computation time decreases with more processes (up to a point)
- Communication time increases due to collective operations
- Optimal process count occurs when marginal communication cost equals marginal computation benefit

## Dependencies

- MPI implementation (OpenMPI, MPICH, or Intel MPI)
- C compiler with MPI support
- Slurm workload manager (for cluster execution)

## License

This code is provided for educational purposes as part of parallel computing coursework.
