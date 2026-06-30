#include <math.h>
#include <float.h>
#include "graph.h"
#include "lab3/comparators.h"
#include "lab3/list/generic.h"
#include "lab4/hash_table/generic.h"


// Граф
int cmpLongLong(const void* a, const void* b) {
    long long id_a = *(const long long*)a;
    long long id_b = *(const long long*)b;
    if (id_a == id_b) {
        return 0;
    }
    return (id_a > id_b) ? 1 : -1;
}

int appendNode (Graph* graph, long long node_id, double lat, double lon) {
    Node* new_node = malloc(sizeof(Node));
    if (!new_node) {
        return -1;
    }
    new_node->id = node_id;
    new_node->lat = lat;
    new_node->lon = lon;
    new_node->neighbors = createList(sizeof(Edge));
    setItemHashTable(graph->nodes, &node_id, &new_node, HashLongLong, cmpLongLong);
    return 0;
}

Node* findNode (Graph* graph, long long id) {
    if (!graph) {
        return NULL;
    }
    Node** node = (Node**)getItemHashTable(graph->nodes, &id, HashLongLong, cmpLongLong);
    if (!node) {
        return NULL;
    }
    return *node;
}

int appendEdge(Graph* graph, long long node_id_from, long long node_id_to, double length, bool oneway, char* name) {
    if (!graph) {
        return -1;
    }
    Node* node_from = findNode(graph, node_id_from);
    Node* node_to = findNode(graph, node_id_to);
    if (!node_from || !node_to) {
        return -1;
    }
    Edge e;
    e.from_id = node_id_from;
    e.to_id = node_id_to;
    e.length = length;
    e.oneway = oneway;
    if (name) {
        strncpy(e.name, name, sizeof(e.name));
    }
    appendItem(node_from->neighbors, &e);
    if (oneway) {
        Edge e_backward = e;
        e_backward.from_id = node_id_to;
        e_backward.to_id = node_id_from;
        appendItem(node_to->neighbors, &e_backward);
    }
    return 0;
}

Graph* createGraph() {
    Graph* graph = malloc(sizeof(Graph));
    if (graph == NULL) {
        return NULL;
    }
    graph->nodes = createHashTable(sizeof(long long), sizeof(Node*));
    return graph;
}

void freeGraph(Graph *graph) {
    if (!graph) {
        return;
    }
    for (int i = 0; i < graph->nodes->capacity; i++) {
        void *value = getVectorItem(graph->nodes->values, i);
        if (*(unsigned char *)value == SLOT_OCCUPIED) {
            Node **node_ptr = (Node **)((char *)value + 1 + graph->nodes->key_size);
            Node *node = *node_ptr;
            freeList(node->neighbors);
            free(node);
        }
    }
    freeHashTable(graph->nodes);
    free(graph);
}


// загрузка данных
void loadNodes(Graph* graph, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return;
    }
    char line[512];
    fgets(line, sizeof(line), file);
    while (fgets(line, sizeof(line), file)) {
        long long id = atoll(strtok(line, ","));
        double lat = atof(strtok(NULL, ","));
        double lon = atof(strtok(NULL, ","));
        appendNode(graph, id, lat, lon);
    }
    fclose(file);
}

void loadEdges(Graph* graph, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return;
    }
    char line[1024];
    fgets(line, sizeof(line), file);
    while (fgets(line, sizeof(line), file)) {
        long long from = atoll(strtok(line, ","));
        long long to = atoll(strtok(NULL, ","));
        double length = atof(strtok(NULL, ","));
        int oneway = atoi(strtok(NULL, ","));
        char* name = strtok(NULL, "\n");
        appendEdge(graph, from, to, length, (bool)oneway, name);
    }
    fclose(file);
}


// дейкстра
long long findNearestNodes(HashTable *nodes, double lat, double lon) {
    if (!nodes) {
        return -1;
    }
    long long id = 0;
    double min_dist = DBL_MAX;
    for (int i = 0; i < nodes->capacity; i++) {
        void *value = getVectorItem(nodes->values, i);
        if (*(unsigned char *)value == SLOT_OCCUPIED) {
            Node **node_ptr = (Node **)((char *)value + 1 + nodes->key_size);
            Node *node = *node_ptr;
            double new_dist = sqrt(pow(lat - node->lat, 2.0) + pow(lon - node->lon, 2.0));
            if (min_dist > new_dist) {
                min_dist = new_dist;
                id = node->id; 
            }
        }
    }
    return id;
}

Queque_node select_min_dist(Vector *queque) {
    double min_dist = DBL_MAX;
    long long min_dist_idx = 0;
    for (int i = 0; i < queque->size; i++) {
        Queque_node *curr_node = (Queque_node*)getVectorItem(queque, i);
        if (min_dist > curr_node->dist) {
            min_dist_idx = i;
            min_dist = curr_node->dist;
        }
    }
    Queque_node res;
    Queque_node *res_copy = (Queque_node*)getVectorItem(queque, min_dist_idx);
    res = *res_copy;
    popVectorItem(queque, min_dist_idx);
    return res;
}

HashTable* dijkstra(Graph *graph, long long start_id, long long finish_id) {
    if (!graph) {
        return NULL;
    }
    HashTable *distances = createHashTable(sizeof(long long), sizeof(Dijkstra_node));
    Dijkstra_node start;
    start.dist = 0.0;
    start.parent_id = -1;
    start.visited = false;
    setItemHashTable(distances, &start_id, &start, HashLongLong, cmpLongLong);
    Vector *queque = createVector(sizeof(Queque_node));
    Queque_node start_queque;
    start_queque.dist = 0.0;
    start_queque.id = start_id;
    appendVectorItem(queque, &start_queque);
    while (queque->size > 0) {
        Queque_node node_min_dist = select_min_dist(queque);
        Dijkstra_node* already_recorded = (Dijkstra_node*)getItemHashTable(distances, &node_min_dist.id, HashLongLong, cmpLongLong);
        if (already_recorded && already_recorded->visited) {
            continue; 
        }
        already_recorded->visited = true;
        if (node_min_dist.id == finish_id) {
            break;
        }
        Node *curr_node = findNode(graph, node_min_dist.id);
        ItemList *curr_neighbour = curr_node->neighbors->head;
        while (curr_neighbour) {
            Edge *edge = (Edge*)curr_neighbour->data;
            long long neighbor_id = edge->to_id;
            double length = edge->length;
            double new_dist = node_min_dist.dist + length;
            Dijkstra_node* neighbour = (Dijkstra_node*)getItemHashTable(distances, &neighbor_id, HashLongLong, cmpLongLong);
            if (!neighbour || neighbour->dist > new_dist) {
                Queque_node q_node;
                q_node.dist = new_dist;
                q_node.id = neighbor_id;
                appendVectorItem(queque, &q_node);
                Dijkstra_node new_node;
                new_node.dist = new_dist;
                new_node.parent_id = curr_node->id;
                new_node.visited = false;
                setItemHashTable(distances, &neighbor_id, &new_node, HashLongLong, cmpLongLong);
            }
            curr_neighbour = curr_neighbour->next;
        }
    }
    vectorFree(queque);
    return distances;
}

void printPath(Graph *graph, HashTable *res, long long finish_id, char* filename) {
    if (!res) {
        return;
    }
    FILE *f = fopen(filename, "w");
    if (!f) {
        return;
    }
    Vector *back_path = createVector(sizeof(long long));
    long long curr_id = finish_id;
    while (curr_id != -1) {
        Dijkstra_node *curr_node = getItemHashTable(res, &curr_id, HashLongLong, cmpLongLong);
        if (!curr_node) {
            break;
        }
        appendVectorItem(back_path, &curr_id);
        curr_id = curr_node->parent_id;
    }
    if (back_path->size > 0) {
        for (int i = back_path->size - 1; i >= 0; i--) {
            long long *id = (long long*)getVectorItem(back_path, i);
            Node *curr_node = findNode(graph, *id);
            if (curr_node) {
                fprintf(f, "%.6lf %.6lf\n", curr_node->lat, curr_node->lon);
            }
        }
    }
    vectorFree(back_path);
    fclose(f);
}
