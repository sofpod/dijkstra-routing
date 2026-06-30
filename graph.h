#ifndef GRAPH_H
#define GRAPH_H

#include "lab3/list/generic.h"
#include "lab3/vector/generic.h"
#include "lab4/hash_table/generic.h"

typedef struct {
    long long from_id;
    long long to_id;
    double length;
    bool oneway;
    char name[128];
} Edge;

typedef struct {
    long long id;
    double lat;
    double lon;
    GenericList* neighbors;
} Node;

typedef struct {
    HashTable* nodes;
} Graph;

typedef struct {
    double dist;
    long long parent_id;
    bool visited;
} Dijkstra_node;

typedef struct {
    double dist;
    long long id;
} Queque_node;

int cmpLongLong(const void* a, const void* b);
int appendNode (Graph* graph, long long node_id, double lat, double lon);
Node* findNode (Graph* graph, long long id);
int appendEdge(Graph* graph, long long node_id_from, long long node_id_to, double length, bool oneway, char* name);
Graph* createGraph();
void freeGraph(Graph *graph);

void loadNodes(Graph* graph, const char* filename);
void loadEdges(Graph* graph, const char* filename);

long long findNearestNodes(HashTable *nodes, double lat, double lon);
Queque_node select_min_dist(Vector *queque);
HashTable* dijkstra(Graph *graph, long long start_id, long long finish_id);
void printPath(Graph *graph, HashTable *res, long long finish_id, char* filename);


#endif // GRAPH_H
