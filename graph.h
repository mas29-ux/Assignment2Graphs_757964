#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX

typedef struct AdjacentNode {
    int vertex;
    int cost;
    struct AdjacentNode *next;
} AdjacentNode;

typedef AdjacentNode *AdjacentNodePtr;

typedef struct AdjacencyList {
    AdjacentNodePtr first;
} AdjacencyList;

typedef struct Graph {
    int vertex_count;
    int edge_count;
    AdjacencyList *lists;
} Graph;

Graph create_graph(int vertex_count);

void add_edge(Graph *graph, int source, int destination, int cost);
void add_edge_undirected(Graph *graph, int vertex_a, int vertex_b, int cost);

void print_graph(Graph *graph);
void destroy_graph(Graph *graph);

int out_degree(Graph *graph, int vertex);

Graph load_graph_weighted(const char *filename);
Graph load_graph_unweighted(const char *filename);
Graph generate_random_graph(int vertex_count, int edge_count, int max_cost);

void graph_test(void);

#endif