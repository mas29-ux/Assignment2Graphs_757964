#include "shortest_path.h"

PathResult dijkstra(Graph *g, int source) {
    int n = g->V;

    PathResult result;
    result.V = n;
    result.dist = malloc(n * sizeof(int));
    result.prev = malloc(n * sizeof(int));

    int *done = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        result.dist[i] = INF;
        result.prev[i] = -1;
    }

    result.dist[source] = 0;

    clock_t begin = clock();

    for (int step = 0; step < n; step++) {
        int current = -1;
        int best = INF;

        for (int i = 0; i < n; i++) {
            if (!done[i] && result.dist[i] < best) {
                best = result.dist[i];
                current = i;
            }
        }

        if (current == -1) {
            break;
        }

        done[current] = 1;

        for (EdgeNodePtr e = g->adj[current].head; e != NULL; e = e->next) {
            int next = e->to;

            if (result.dist[current] == INF) {
                continue;
            }

            int candidate = result.dist[current] + e->weight;

            if (!done[next] && candidate < result.dist[next]) {
                result.dist[next] = candidate;
                result.prev[next] = current;
            }
        }
    }

    result.time_ms = (clock() - begin) * 1000 / CLOCKS_PER_SEC;

    free(done);
    return result;
}

PathResult bellman_ford(Graph *g, int source) {
    int n = g->V;

    PathResult result;
    result.V = n;
    result.dist = malloc(n * sizeof(int));
    result.prev = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        result.dist[i] = INF;
        result.prev[i] = -1;
    }

    result.dist[source] = 0;

    clock_t begin = clock();

    for (int pass = 1; pass < n; pass++) {
        int updated = 0;

        for (int from = 0; from < n; from++) {
            if (result.dist[from] == INF) {
                continue;
            }

            for (EdgeNodePtr e = g->adj[from].head; e != NULL; e = e->next) {
                int to = e->to;
                int candidate = result.dist[from] + e->weight;

                if (candidate < result.dist[to]) {
                    result.dist[to] = candidate;
                    result.prev[to] = from;
                    updated = 1;
                }
            }
        }

        if (!updated) {
            break;
        }
    }

    result.time_ms = (clock() - begin) * 1000 / CLOCKS_PER_SEC;

    return result;
}

void print_path(PathResult *r, int source, int dest) {
    if (r->dist[dest] == INF) {
        printf("  path unavailable from %d to %d\n", source, dest);
        return;
    }

    int route[1000];
    int count = 0;

    for (int node = dest; node != -1 && count < 1000; node = r->prev[node]) {
        route[count++] = node;
    }

    printf("  %d to %d | distance: %d | route: ",
           source, dest, r->dist[dest]);

    for (int i = count - 1; i >= 0; i--) {
        printf("%d", route[i]);

        if (i > 0) {
            printf(" -> ");
        }
    }

    printf("\n");
}

void print_all_distances(PathResult *r, int source) {
    printf("  shortest distances from %d:\n", source);

    for (int i = 0; i < r->V; i++) {
        if (r->dist[i] == INF) {
            printf("    vertex %d: unreachable\n", i);
        } else {
            printf("    vertex %d: %d\n", i, r->dist[i]);
        }
    }
}

void destroy_result(PathResult *r) {
    if (r == NULL) {
        return;
    }

    free(r->dist);
    free(r->prev);

    r->dist = NULL;
    r->prev = NULL;
    r->V = 0;
    r->time_ms = 0;
}

void shortest_path_test(void) {
    printf("\n=== Shortest Path Tests ===\n\n");

    Graph g = create_graph(5);

    add_edge_undirected(&g, 0, 1, 4);
    add_edge_undirected(&g, 0, 2, 1);
    add_edge_undirected(&g, 2, 1, 2);
    add_edge_undirected(&g, 1, 3, 5);
    add_edge_undirected(&g, 3, 4, 3);

    printf("Running Dijkstra from vertex 0:\n");
    PathResult dijkstra_result = dijkstra(&g, 0);
    print_all_distances(&dijkstra_result, 0);

    int dijkstra_ok =
        dijkstra_result.dist[0] == 0 &&
        dijkstra_result.dist[1] == 3 &&
        dijkstra_result.dist[2] == 1 &&
        dijkstra_result.dist[3] == 8 &&
        dijkstra_result.dist[4] == 11;

    printf("\n  Dijkstra expected distances: 0, 3, 1, 8, 11\n");
    printf("  Dijkstra test: %s\n", dijkstra_ok ? "PASS" : "FAIL");

    printf("\nRunning Bellman-Ford from vertex 0:\n");
    PathResult bellman_result = bellman_ford(&g, 0);
    print_all_distances(&bellman_result, 0);

    int bellman_ok =
        bellman_result.dist[0] == 0 &&
        bellman_result.dist[1] == 3 &&
        bellman_result.dist[2] == 1 &&
        bellman_result.dist[3] == 8 &&
        bellman_result.dist[4] == 11;

    printf("\n  Bellman-Ford expected distances: 0, 3, 1, 8, 11\n");
    printf("  Bellman-Ford test: %s\n", bellman_ok ? "PASS" : "FAIL");

    int matching = 1;

    for (int i = 0; i < g.V; i++) {
        if (dijkstra_result.dist[i] != bellman_result.dist[i]) {
            matching = 0;
            break;
        }
    }

    printf("\n  Algorithm comparison: %s\n",
           matching ? "same distances" : "different distances");

    printf("\nReconstructed path from 0 to 4:\n");
    print_path(&dijkstra_result, 0, 4);

    destroy_result(&dijkstra_result);
    destroy_result(&bellman_result);
    destroy_graph(&g);

    printf("\nShortest path testing finished.\n");
}