/*
 * KIT205 Assignment 2
 * Social Network Shortest Path Investigation
 * student ; MUHAMMAD AZAN SIKANDAR
 * STUD ID : 757964 
 * RESOURCE AND REFERENCES : LECTURES SLIDES OF KIT 205 
 *
 * Focus:
 *   - Build a weighted social-network graph
 *   - Run shortest-path algorithms from a chosen source
 *   - Compare Dijkstra and Bellman-Ford on generated graphs
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "graph.h"
#include "shortest_path.h"

static void compare_algorithms(void) {
    printf("\n====== Shortest Path Runtime Comparison ======\n\n");
    printf("Graph type: randomly generated weighted social network\n");
    printf("Source vertex: 0\n");
    printf("Weights: positive interaction distances\n\n");

    srand(42);

    printf("%-12s %-12s %-18s %-18s %-10s\n",
           "Vertices", "Edges", "Dijkstra", "Bellman-Ford", "Ratio");
    printf("----------------------------------------------------------------------\n");

    int sizes[] = {100, 500, 1000, 2000, 5000};
    int size_count = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < size_count; i++) {
        int vertices = sizes[i];
        int requested_edges = vertices * 5;
        int trials = 3;

        Graph graph = generate_random_graph(vertices, requested_edges, 100);

        long dijkstra_sum = 0;
        long bellman_sum = 0;

        for (int trial = 0; trial < trials; trial++) {
            PathResult dijkstra_result = dijkstra(&graph, 0);
            PathResult bellman_result = bellman_ford(&graph, 0);

            dijkstra_sum += dijkstra_result.time_ms;
            bellman_sum += bellman_result.time_ms;

            if (trial == 0) {
                int same_result = 1;

                for (int v = 0; v < vertices; v++) {
                    if (dijkstra_result.dist[v] != bellman_result.dist[v]) {
                        same_result = 0;
                        break;
                    }
                }

                if (!same_result) {
                    printf("WARNING: different distances found for V=%d\n", vertices);
                }
            }

            destroy_result(&dijkstra_result);
            destroy_result(&bellman_result);
        }

        long dijkstra_avg = dijkstra_sum / trials;
        long bellman_avg = bellman_sum / trials;

        if (dijkstra_avg == 0 && bellman_avg == 0) {
            printf("%-12d %-12d %-18ld %-18ld %-10s\n",
                   vertices, graph.E, dijkstra_avg, bellman_avg, "-");
        } else if (dijkstra_avg == 0) {
            printf("%-12d %-12d %-18ld %-18ld %-10s\n",
                   vertices, graph.E, dijkstra_avg, bellman_avg, "very high");
        } else {
            double ratio = (double)bellman_avg / (double)dijkstra_avg;

            printf("%-12d %-12d %-18ld %-18ld %-10.1fx\n",
                   vertices, graph.E, dijkstra_avg, bellman_avg, ratio);
        }

        destroy_graph(&graph);
    }

    printf("\n====== Edge Density Experiment ======\n\n");
    printf("Fixed vertex count: 1000\n\n");

    printf("%-12s %-12s %-18s %-18s\n",
           "Edges", "Avg degree", "Dijkstra", "Bellman-Ford");
    printf("--------------------------------------------------------------\n");

    int edge_options[] = {2000, 5000, 10000, 20000, 50000};
    int edge_option_count = sizeof(edge_options) / sizeof(edge_options[0]);

    for (int i = 0; i < edge_option_count; i++) {
        Graph graph = generate_random_graph(1000, edge_options[i], 100);

        PathResult dijkstra_result = dijkstra(&graph, 0);
        PathResult bellman_result = bellman_ford(&graph, 0);

        printf("%-12d %-12d %-18ld %-18ld\n",
               graph.E,
               graph.E / 1000,
               dijkstra_result.time_ms,
               bellman_result.time_ms);

        destroy_result(&dijkstra_result);
        destroy_result(&bellman_result);
        destroy_graph(&graph);
    }

    printf("\nComplexity summary:\n");
    printf("  Dijkstra with array selection: O(V^2 + E)\n");
    printf("  Bellman-Ford:                 O(VE)\n");
    printf("  As the graph becomes denser, Bellman-Ford is expected to grow more quickly.\n");
}

static void show_social_network_demo(void) {
    printf("\n====== Example Social Network ======\n\n");

    printf("Vertices represent people.\n");
    printf("Edges represent social connections.\n");
    printf("Lower edge weight means a closer relationship.\n\n");

    const char *names[] = {
        "Alice", "Bob", "Charlie", "Dave",
        "Eve", "Frank", "Grace", "Helen"
    };

    Graph graph = create_graph(8);

    add_edge_undirected(&graph, 0, 1, 2);
    add_edge_undirected(&graph, 0, 2, 4);
    add_edge_undirected(&graph, 1, 3, 1);
    add_edge_undirected(&graph, 1, 4, 6);
    add_edge_undirected(&graph, 2, 3, 3);
    add_edge_undirected(&graph, 2, 6, 7);
    add_edge_undirected(&graph, 3, 5, 1);
    add_edge_undirected(&graph, 4, 5, 3);
    add_edge_undirected(&graph, 5, 7, 2);
    add_edge_undirected(&graph, 6, 7, 5);

    printf("People in the network:\n");
    for (int i = 0; i < 8; i++) {
        printf("  %d = %s\n", i, names[i]);
    }

    printf("\nShortest social distance from Alice using Dijkstra:\n");

    PathResult dijkstra_result = dijkstra(&graph, 0);
    print_all_distances(&dijkstra_result, 0);

    printf("\nRoutes from Alice:\n");
    for (int person = 1; person < 8; person++) {
        print_path(&dijkstra_result, 0, person);
    }

    PathResult bellman_result = bellman_ford(&graph, 0);

    int same_distances = 1;
    for (int i = 0; i < 8; i++) {
        if (dijkstra_result.dist[i] != bellman_result.dist[i]) {
            same_distances = 0;
            break;
        }
    }

    printf("\nBellman-Ford verification: %s\n",
           same_distances ? "matching results" : "different results");

    printf("Runtime: Dijkstra = %ld ms, Bellman-Ford = %ld ms\n",
           dijkstra_result.time_ms,
           bellman_result.time_ms);

    destroy_result(&dijkstra_result);
    destroy_result(&bellman_result);
    destroy_graph(&graph);
}

static void test_graph_from_file(void) {
    printf("\n====== File Input Test ======\n\n");

    Graph graph = load_graph_weighted("social_network.txt");

    if (graph.V == 0) {
        printf("No input file found. File-based test skipped.\n");
        return;
    }

    printf("Graph loaded successfully: %d vertices, %d edges\n",
           graph.V, graph.E);

    PathResult dijkstra_result = dijkstra(&graph, 0);
    PathResult bellman_result = bellman_ford(&graph, 0);

    printf("\nDijkstra distances from vertex 0:\n");
    print_all_distances(&dijkstra_result, 0);

    int same_distances = 1;

    for (int i = 0; i < graph.V; i++) {
        if (dijkstra_result.dist[i] != bellman_result.dist[i]) {
            same_distances = 0;
            break;
        }
    }

    printf("\nAlgorithm agreement: %s\n",
           same_distances ? "YES" : "NO");

    printf("Runtime: Dijkstra = %ld ms, Bellman-Ford = %ld ms\n",
           dijkstra_result.time_ms,
           bellman_result.time_ms);

    destroy_result(&dijkstra_result);
    destroy_result(&bellman_result);
    destroy_graph(&graph);
}

int main(void) {
    printf("KIT205 Assignment 2\n");
    printf("Social Network Shortest Path Analysis\n");
    printf("Algorithms: Dijkstra and Bellman-Ford\n");
    printf("================================================\n");

    srand(42);

    graph_test();
    shortest_path_test();

    show_social_network_demo();
    test_graph_from_file();
    compare_algorithms();

    printf("\n================================================\n");
    printf("Program finished.\n");

    return 0;
}