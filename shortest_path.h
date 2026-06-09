#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include "graph.h"

/*
 * Holds the output produced by a shortest-path algorithm.
 */
typedef struct ShortestPathResult {
    int *distance;      // shortest path  from the start vertex
    int *parent;        // previous vertex will be utilised for the  rebuilding each path
    int vertex_count;   // total number of vertices in the graph
    long elapsed_ms;    // running time will be measured in  milliseconds
} ShortestPathResult;

ShortestPathResult run_dijkstra(Graph *graph, int start_vertex);
ShortestPathResult run_bellman_ford(Graph *graph, int start_vertex);

void display_path(ShortestPathResult *result, int start_vertex, int end_vertex);
void display_distances(ShortestPathResult *result, int start_vertex);
void free_path_result(ShortestPathResult *result);

void test_shortest_paths(void);

#endif