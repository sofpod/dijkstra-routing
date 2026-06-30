#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "graph.h"
#include "lab4/hash_table/generic.h"


void test_create_graph() {
    printf("1. Создание графа\n");
    Graph* g = createGraph();
    assert(g != NULL);
    assert(g->nodes != NULL);
    freeGraph(g);
    printf("+\n");
}

void test_append_node1() {
    printf("2. Добавление и поиск вершины\n");
    Graph* g = createGraph();
    int res = appendNode(g, 100, 55.0, 37.0);
    assert(res == 0);
    Node* node = findNode(g, 100);
    assert(node != NULL);
    assert(node->id == 100);
    assert(node->lat == 55.0);
    assert(node->lon == 37.0);
    freeGraph(g);
    printf("+\n");
}

void test_find_node_not_in_graph() {
    printf("3. Поиск несуществующей вершины\n");
    Graph* g = createGraph();
    appendNode(g, 1, 0.0, 0.0);
    Node* n = findNode(g, 999.0);
    assert(n == NULL);
    freeGraph(g);
    printf("+\n");
}

void test_find_node_in_null_graph() {
    printf("4. Поиск в пустом графе\n");
    Node* n = findNode(NULL, 1);
    assert(n == NULL);
    printf("+\n");
}

void test_append_edge_missing_nodes() {
    printf("5. Добавление ребра между несуществующими вершинами\n");
    Graph* g = createGraph();
    appendNode(g, 1, 0.0, 0.0);
    int res = appendEdge(g, 1, 99, 10.0, true, "");
    assert(res == -1);
    freeGraph(g);
    printf("+\n");
}

void test_append_nodes() {
    printf("6. Добавление вершин\n");
    Graph* g = createGraph();
    appendNode(g, 1, 10.0, 10.0);
    appendNode(g, 2, 20.0, 20.0);
    appendNode(g, 3, 30.0, 30.0);
    assert(findNode(g, 1) != NULL);
    assert(findNode(g, 2) != NULL);
    assert(findNode(g, 3) != NULL);
    freeGraph(g);
    printf("+\n");
}

void test_free_null_graph() {
    printf("7. Удаление пустого графа\n");
    freeGraph(NULL);
    printf("+\n");
}

//дейкстра
void test_nearest_node() {
    printf("8. Нахождение ближайшей вершины графа\n");
    Graph *g = createGraph();
    appendNode(g, 10, 1.0, 1.0);
    appendNode(g, 20, 5.0, 5.0);
    long long found = findNearestNodes(g->nodes, 1.1, 0.9);
    assert(found == 10);
    found = findNearestNodes(g->nodes, 4.5, 4.8);
    assert(found == 20);
    freeGraph(g);
    printf("+\n");
}

double get_dist_from_res(HashTable *res, long long id) {
    Dijkstra_node *node = (Dijkstra_node *)getItemHashTable(res, &id, HashLongLong, cmpLongLong);
    if (!node) {
        return -1.0;
    }
    return node->dist;
}

void test_dijkstra1() {
    printf("9. Кратчайший путь через промежуточную точку\n");
    Graph *g = createGraph();
    appendNode(g, 1, 0.0, 0.0);
    appendNode(g, 2, 10.0, 0.0);
    appendNode(g, 3, 5.0, 1.0);
    appendEdge(g, 1, 2, 100.0, true, "");
    appendEdge(g, 1, 3, 5.1, true, "");
    appendEdge(g, 3, 2, 5.1, true, "");
    HashTable *res = dijkstra(g, 1, 2);
    assert(res != NULL);
    double final_dist = get_dist_from_res(res, 2);
    assert(fabs(final_dist - 10.2) < 0.0001);
    freeGraph(g);
    freeHashTable(res);
    printf("+\n");
}

void test_dijkstra2() {
    printf("10. Базовый случай\n");
    Graph *g = createGraph();
    appendNode(g, 1, 1.5, 6.3);
    appendNode(g, 2, 4.5, 6.3);
    appendNode(g, 3, 3.0, 8.0);
    appendEdge(g, 1, 2, 100.0, true, "");
    appendEdge(g, 1, 3, 2.27, true, "");
    appendEdge(g, 3, 2, 2.27, true, "");
    HashTable *res = dijkstra(g, 1, 2);
    assert(res != NULL);
    double final_dist = get_dist_from_res(res, 2);
    assert(fabs(final_dist - 4.54) < 0.0001);
    freeGraph(g);
    freeHashTable(res);
    printf("+\n");
}

void test_dijkstra3() {
    printf("11. Цепочка из четырех вершин\n");
    Graph *g = createGraph();
    appendNode(g, 1, 0.0, 0.0);
    appendNode(g, 2, 20.0, 20.0);
    appendNode(g, 3, 10.0, 0.0);
    appendNode(g, 4, 10.0, 20.0);
    appendEdge(g, 1, 2, 100.0, true, "");
    appendEdge(g, 1, 3, 10.0, true, "");
    appendEdge(g, 3, 4, 20.0, true, "");
    appendEdge(g, 4, 2, 10.0, true, "");
    HashTable *res = dijkstra(g, 1, 2);
    assert(res != NULL);
    double final_dist = get_dist_from_res(res, 2);
    assert(fabs(final_dist - 40.0) < 0.0001);
    freeGraph(g);
    freeHashTable(res);
    printf("+\n");
}

void test_dijkstra4() {
    printf("12. Еще базовые случаи\n");
    Graph *g = createGraph();
    appendNode(g, 1, 0, 0);
    appendNode(g, 2, 0, 2);
    appendNode(g, 3, 1, 0);
    appendNode(g, 4, 1, 2);
    appendNode(g, 5, 0, 5);
    appendEdge(g, 1, 2, 10.0, true, "");
    appendEdge(g, 1, 3, 1.0, true, "");
    appendEdge(g, 3, 4, 1.0, true, "");
    appendEdge(g, 4, 2, 1.0, true, "");
    appendEdge(g, 2, 5, 10.0, true, "");
    //Выбор пути из нескольких
    HashTable *res1 = dijkstra(g, 1, 2);
    assert(fabs(get_dist_from_res(res1, 2) - 3.0) < 1e-9);
    //Недостижимая вершина
    appendNode(g, 6, 10, 10);
    HashTable *res2 = dijkstra(g, 1, 6);
    assert(getItemHashTable(res2, &(long long){6}, HashLongLong, cmpLongLong) == NULL);
    freeGraph(g);
    freeHashTable(res1);
    freeHashTable(res2);
    printf("+\n");
}

void test_dijkstra_null() {
    printf("13. Пустой ввод, граничные случаи\n");
    Graph *g = createGraph();
    appendNode(g, 1, 0.0, 0.0);
    appendNode(g, 2, 1.0, 1.0);
    appendEdge(g, 1, 2, 1.41, true, NULL);
    // Граф NULL
    HashTable *res_null = dijkstra(NULL, 1, 2);
    assert(res_null == NULL);
    // Cтарт и финиш совпали
    HashTable *res_same = dijkstra(g, 1, 1);
    assert(res_same != NULL);
    double d = get_dist_from_res(res_same, 1);
    assert(fabs(d - 0.0) < 1e-9);
    freeGraph(g);
    freeHashTable(res_same);
    printf("+\n"); 
}

void test_print_path() {
    printf("14. Проверка сохранения пути в файл\n");
    Graph *g = createGraph();
    appendNode(g, 1, 10.0, 10.0);
    appendNode(g, 2, 20.0, 20.0);
    appendEdge(g, 1, 2, 14.14, true, "");
    HashTable *res = dijkstra(g, 1, 2);
    char *test_file = "test_path.txt";
    printPath(g, res, 2, test_file);
    // Проверка содержимого файла
    FILE *f = fopen(test_file, "r");
    assert(f != NULL);
    double lat, lon;
    // Старт
    int count = fscanf(f, "%lf %lf", &lat, &lon);
    assert(count == 2);
    assert(fabs(lat - 10.0) < 1e-6 && fabs(lon - 10.0) < 1e-6);
    // Финиш
    count = fscanf(f, "%lf %lf", &lat, &lon);
    assert(count == 2);
    assert(fabs(lat - 20.0) < 1e-6 && fabs(lon - 20.0) < 1e-6);
    fclose(f);
    remove(test_file);
    freeHashTable(res);
    freeGraph(g);
    printf("+\n");
}

void test_load_nodes() {
    printf("15. Загрузка вершин\n");
    char *filename = "test_nodes.csv";
    FILE *f = fopen(filename, "w");
    fprintf(f, "id,lat,lon\n");
    fprintf(f, "100,55.75,37.61\n");
    fprintf(f, "200,59.93,30.33\n");
    fclose(f);
    Graph *g = createGraph();
    loadNodes(g, filename);
    Node *n1 = findNode(g, 100);
    assert(n1 != NULL);
    assert(fabs(n1->lat - 55.75) < 1e-6);
    Node *n2 = findNode(g, 200);
    assert(n2 != NULL);
    assert(fabs(n2->lon - 30.33) < 1e-6);
    freeGraph(g);
    remove(filename);
    printf("+\n");
}

void test_load_edges() {
    printf("16. Загрузка ребер\n");
    Graph *g = createGraph();
    appendNode(g, 1, 0, 0);
    appendNode(g, 2, 1, 1);
    char *filename = "test_edges.csv";
    FILE *f = fopen(filename, "w");
    fprintf(f, "from,to,length,oneway,name\n");
    fprintf(f, "1,2,1.41,1,Nevsky Avenue\n");
    fclose(f);
    loadEdges(g, filename);
    Node *n1 = findNode(g, 1);
    assert(n1->neighbors->head->next == NULL);
    Node *n2 = findNode(g, 2);
    assert(n2->neighbors->head->next == NULL);
    Edge *e = (Edge*)n1->neighbors->head->data;
    assert(strcmp(e->name, "Nevsky Avenue") == 0);
    freeGraph(g);
    remove(filename);
    printf("+\n");
}


int main() {
    printf("Тестирование графа\n");
    test_create_graph();
    test_append_node1();
    test_find_node_not_in_graph();
    test_find_node_in_null_graph();
    test_append_edge_missing_nodes();
    test_append_nodes();
    test_free_null_graph();

    printf("\n\nТестирование дейкстры\n");
    test_nearest_node();
    test_dijkstra1();
    test_dijkstra2();
    test_dijkstra3();
    test_dijkstra4();
    test_dijkstra_null();

    printf("\n\nТестирование прочих функций\n");
    test_print_path();
    test_load_nodes();
    test_load_edges();
}
