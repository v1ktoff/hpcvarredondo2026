# BFS 1D implementation
This a simple BFS 1D implementation with MPI. It is designed for large-scale graphs that don't fit into the memory of a single node, distributing both data and computation across multiple processes.
The parallel version follows the classic 1D vertex partitioning approach: each MPI process owns a subset of vertices and their adjacency lists.

# Algorithm
Initialization:

    Each process receives a vertex range [start, end9).

    Only adjacency lists for those vertices are stored.

    Distances initialized to -1 (infinity).

Initial frontier:

    If the root vertex is in my range, mark distance 0 and add to local frontier.

Main loop:

    While there is a global frontier:

        Each process generates new visited vertices from its local frontier.

        Determine which processes own those vertices.

        Communicate requests and update distances.

        Form the new frontier.

