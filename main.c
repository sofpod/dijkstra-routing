#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        return 1;
    }
    char *data_dir = argv[1];
    char *input_path = argv[2];
    char *output_path = argv[3];
    char nodes_csv[512];
    char edges_csv[512];
    sprintf(nodes_csv, "%s/nodes.csv", data_dir);
    sprintf(edges_csv, "%s/edges.csv", data_dir);
    Graph *graph = createGraph();
    if (!graph) {
        return 1; 
    }
    loadNodes(graph, nodes_csv);
    loadEdges(graph, edges_csv);
    FILE *f = fopen(input_path, "r");
    if (!f) {
        freeGraph(graph);
        return 1;
    }
    double lat1;
    double lon1;
    double lat2;
    double lon2;
    if (fscanf(f, "%lf %lf", &lat1, &lon1) != 2 || fscanf(f, "%lf %lf", &lat2, &lon2) != 2) {
        fclose(f);
        return 1;
    }
    fclose(f);
    long long start_id = findNearestNodes(graph->nodes, lat1, lon1);
    long long finish_id = findNearestNodes(graph->nodes, lat2, lon2);
    HashTable *res = dijkstra(graph, start_id, finish_id);
    printPath(graph, res, finish_id, output_path);
    freeHashTable(res);
    freeGraph(graph);
    return 0;
}
