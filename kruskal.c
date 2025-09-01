#include <stdio.h>
#include <stdlib.h>

// Global variables
int i, j, a, b, u, v, ne = 1, n; // ne = number of edges in the MST
int parent[25];                  // Array to store parent of each node for union-find
int adj[25][25];                 // Adjacency matrix for graph representation
int min, mincost = 0;            // Variables to store minimum edge weight and total cost of MST

// Function to find the root of a subset (for union-find)
int find(int i) {
    while (parent[i])            // Traverse up until the root is found
        i = parent[i];
    return i;
}

// Function to unite two subsets (for union-find)
int uni(int i, int j) {
    if (i != j) {                // If roots are different, unite the subsets
        parent[j] = i;
        return 1;                // Return 1 indicating successful union
    }
    return 0;                    // Return 0 indicating subsets are already connected
}

int main() {
    // Input: Number of nodes in the graph     
    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    // Input: Adjacency matrix for the graph
    printf("\nEnter the adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (j > i) { // Input for upper triangular matrix only
                printf("Value of cost[%d][%d]: ", i + 1, j + 1);
                scanf("%d", &adj[i][j]);
                adj[j][i] = adj[i][j]; // Copy to symmetric position (undirected graph)
            } else if (i == j) {
                adj[i][j] = 0; // No self-loops; set diagonal elements to 0
            }
        }
    }

    // Display the input adjacency matrix
    printf("\nThe cost of adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d\t", adj[i][j]);
        }
        printf("\n");
    }

    // Kruskal's Algorithm: Find Minimum Spanning Tree (MST)
    printf("\nEdges of the minimum cost spanning tree:\n");
    while (ne < n) { // Loop until MST contains n-1 edges
        // Find the smallest edge in the adjacency matrix
        min = 999; // Initialize minimum value as a large number
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (adj[i][j] < min && adj[i][j] != 0) { // Ignore zero (no edge)
                    min = adj[i][j]; // Update minimum edge weight
                    a = u = i;       // Store starting node
                    b = j;           // Store ending node
                }
            }
        }

        // Find roots of the subsets for the selected edge
        u = find(a);
        v = find(b);

        // If the edge does not form a cycle, add it to the MST
        if (uni(u, v)) {
            printf(" Edge %d: (%d - %d) cost: %d\n", ne++, a + 1, b + 1, min);
            mincost += min; // Add edge cost to total MST cost
        }

        // Mark the edge as processed by setting its weight to a large number
        adj[a][b] = adj[b][a] = 999;
    }

    // Output: Total cost of the MST
    printf("\nMinimum cost of spanning tree = %d\n", mincost);

    return 0;
}
