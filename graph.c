#include "graph.h"
#include <string.h>

Graph create_graph(int v) {
    Graph graph;

    graph.V = v;
    graph.E = 0;
    graph.adj = malloc(sizeof(EdgeList) * v);

    for (int i = 0; i < v; i++) {
        graph.adj[i].head = NULL;
    }

    return graph;
}

void add_edge(Graph *g, int from, int to, int weight) {
    EdgeNodePtr edge = malloc(sizeof(struct edgeNode));

    edge->to = to;
    edge->weight = weight;
    edge->next = g->adj[from].head;

    g->adj[from].head = edge;
    g->E++;
}

void add_edge_undirected(Graph *g, int u, int v, int weight) {
    add_edge(g, u, v, weight);
    add_edge(g, v, u, weight);
}

void print_graph(Graph *g) {
    for (int vertex = 0; vertex < g->V; vertex++) {
        printf("  vertex %d:", vertex);

        for (EdgeNodePtr edge = g->adj[vertex].head; edge != NULL; edge = edge->next) {
            printf(" -> %d[%d]", edge->to, edge->weight);
        }

        printf("\n");
    }
}

int out_degree(Graph *g, int v) {
    int degree = 0;

    for (EdgeNodePtr edge = g->adj[v].head; edge != NULL; edge = edge->next) {
        degree++;
    }

    return degree;
}

void destroy_graph(Graph *g) {
    if (g == NULL || g->adj == NULL) {
        return;
    }

    for (int i = 0; i < g->V; i++) {
        EdgeNodePtr edge = g->adj[i].head;

        while (edge != NULL) {
            EdgeNodePtr next_edge = edge->next;
            free(edge);
            edge = next_edge;
        }

        g->adj[i].head = NULL;
    }

    free(g->adj);

    g->adj = NULL;
    g->V = 0;
    g->E = 0;
}

Graph load_graph_weighted(const char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Could not open file: %s\n", filename);
        Graph empty_graph = {0, 0, NULL};
        return empty_graph;
    }

    int vertices = 0;
    fscanf(file, "%d", &vertices);

    Graph graph = create_graph(vertices);

    int from;
    int to;
    int weight;

    while (fscanf(file, "%d,%d,%d", &from, &to, &weight) == 3) {
        add_edge(&graph, from, to, weight);
    }

    fclose(file);
    return graph;
}

Graph load_graph_unweighted(const char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Could not open file: %s\n", filename);
        Graph empty_graph = {0, 0, NULL};
        return empty_graph;
    }

    int vertices = 0;
    fscanf(file, "%d", &vertices);

    Graph graph = create_graph(vertices);

    int from;
    int to;

    while (fscanf(file, "%d,%d", &from, &to) == 2) {
        add_edge_undirected(&graph, from, to, 1);
    }

    fclose(file);
    return graph;
}

Graph generate_random_graph(int v, int e, int max_weight) {
    Graph graph = create_graph(v);

    for (int i = 0; i < v - 1; i++) {
        int weight = 1 + rand() % max_weight;
        add_edge_undirected(&graph, i, i + 1, weight);
    }

    int undirected_edges_added = v - 1;

    while (undirected_edges_added < e) {
        int from = rand() % v;
        int to = rand() % v;

        if (from == to) {
            continue;
        }

        int weight = 1 + rand() % max_weight;
        add_edge_undirected(&graph, from, to, weight);
        undirected_edges_added++;
    }

    return graph;
}

void graph_test(void) {
    printf("=== Graph Structure Test ===\n\n");

    Graph graph = create_graph(5);

    add_edge_undirected(&graph, 0, 1, 4);
    add_edge_undirected(&graph, 0, 2, 1);
    add_edge_undirected(&graph, 1, 3, 1);
    add_edge_undirected(&graph, 2, 1, 2);
    add_edge_undirected(&graph, 2, 3, 5);
    add_edge_undirected(&graph, 3, 4, 3);

    printf("Created sample graph with 5 vertices:\n");
    print_graph(&graph);

    printf("\nDegree check:\n");

    for (int vertex = 0; vertex < graph.V; vertex++) {
        printf("  vertex %d has degree %d\n",
               vertex,
               out_degree(&graph, vertex));
    }

    printf("\nVertex count: %d\n", graph.V);
    printf("Stored edge count: %d\n", graph.E);

    int passed = (graph.V == 5 && graph.E == 12);
    printf("Graph test result: %s\n", passed ? "PASS" : "FAIL");

    destroy_graph(&graph);

    printf("Graph structure test finished.\n");
}