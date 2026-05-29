#!/bin/bash
#SBATCH --job-name=bfs_bench
#SBATCH --nodes=1-10
#SBATCH --ntasks-per-node=2
#SBATCH --array=1-20
#SBATCH --output=logs/bfs_%A_%a.out

if [ $SLURM_ARRAY_TASK_ID -eq 1 ]; then
    mpicc -O3 bfs.c -o bfs_mpi
fi
sleep 2

PROCESOS=$SLURM_ARRAY_TASK_ID

RESULTADOS="resultado_proc_${PROCESOS}.txt"

echo "Ejecutando prueba para $PROCESOS procesos..."

OUTPUT=$(srun -n $PROCESOS ./bfs_mpi 2>&1)

# Extraer tiempos
TIEMPO_TOTAL=$(echo "$OUTPUT" | grep "Tiempo TOTAL:" | awk '{print $3}')
TIEMPO_COMPUTO=$(echo "$OUTPUT" | grep "Tiempo CÓMPUTO:" | awk '{print $3}')
TIEMPO_COMUNIC=$(echo "$OUTPUT" | grep "Tiempo COMUNICACIÓN:" | awk '{print $3}')
NIVELES=$(echo "$OUTPUT" | grep "Niveles BFS:" | awk '{print $3}')

# Guardar el resultado individual
echo "$PROCESOS $TIEMPO_TOTAL $TIEMPO_COMPUTO $TIEMPO_COMUNIC $NIVELES" > $RESULTADOS
