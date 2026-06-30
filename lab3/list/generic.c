#include "generic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GenericList *createList(size_t elem_size)
{
    // TODO - имплементировать
    GenericList *list = malloc(sizeof(GenericList));
    if (!list) {
        printf("Memory allocation failed\n"); // Ошибка выделения памяти
        return NULL;
    }
    list->head = NULL;
    list->elem_size = elem_size;
    return list;
}

void appendItem(GenericList *list, void *data)
{
    // TODO - имплементировать
    if (!list || !data) { // O(1)
        return; // O(1)
    }
    ItemList *new_node = malloc(sizeof(ItemList)); // O(1)
    if (!new_node) { // O(1)
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для нового узла
        return; // Ошибка выделения памяти для нового узла
    }
    new_node->data = malloc(list->elem_size); // O(1)
    if (!new_node->data) { // O(1)
        free(new_node); // O(1)
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для новых данных
        return; // Ошибка выделения памяти для новых данных - O(1)
    }
    memcpy(new_node->data, data, list->elem_size); // O(1)
    new_node->next = NULL; // O(1)
    if (!list->head) { // O(1)
        list->head = new_node; // Список пуст, новый узел становится головой - O(1)
    } else {
        ItemList *current = list->head; // O(1)
        while (current->next) { // O(N)
            current = current->next; // O(N) * O(1)
        }
        current->next = new_node; // O(N) * O(1)
    }
}
/*
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация оптимальна. Поскольку список содержит указатель только на первый элемент, 
в худшем случае необходимо выполнить поиск по всем N узлам, чтобы найти конец списка. 
*/

int findItem(GenericList *list, void *value, EqualsFunc cmp)
{
    // TODO - имплементировать
    if (!list || !list->head) { // O(1)
        return -1; // O(1)
    }
    ItemList *current = list->head; // O(1)
    int index = 0; // O(1)
    while (current) { // O(N)
        if (cmp(current->data, value)) { // O(N) * O(1)
            return index; // O(N) * O(1)
        }
        current = current->next; // O(N) * O(1)
        index++; // O(N) * O(1)
    }
    return -1; // O(1)
}
/*
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация оптимальна. Поиск требует перебора всех N узлов, 
поскольку доступ к элементам в списке осуществляется 
только последовательно от первого к последнему. 
*/

void *popItem(GenericList *list, size_t index)
{
    // TODO - имплементировать
    if (!list ||!list->head) { // O(1)
        return NULL; // O(1)
    }
    ItemList *current = list->head; // O(1)
    ItemList *previous = NULL; // O(1)
    size_t i = 0; // O(1)
    while (current && i < index) { // O(N)
        previous = current; // O(N) * O(1)
        current = current->next; // O(N) * O(1)
        i++; // O(N) * O(1)
    }
    if (current == NULL) { // O(1)
        return NULL; // Индекс вне диапазона - O(1)
    }
    ItemList *node_to_remove = current; // O(1)
    void *data_copy = malloc(list->elem_size); // O(1)
    if (!data_copy) { // O(1)
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для копии данных
        return NULL; // O(1)
    }
    memcpy(data_copy, node_to_remove->data, list->elem_size); // O(1)
    if (previous == 0) { // O(1)
        list->head = node_to_remove->next; // Обновление головы списка, если удаляем первый элемент - O(1)
    } else { // O(1)
        previous->next = node_to_remove->next; // Обновления связи предыдущего узла - O(1)
    }
    free(node_to_remove->data); // Освобождение памяти от данных узла - O(1)
    free(node_to_remove); // Освобождение памяти от узла - O(1)
    return data_copy; // O(1)
}
/*
N — текущий размер списка.
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация оптимальна. Сложность Θ(N) определяется циклом, 
который в худшем случае (удаление последнего элемента) проходит цикл N раз.
*/

void freeList(GenericList *list)
{
    // TODO - имплементировать
    if (!list) {
        return;
    }
    ItemList *current = list->head;
    while (current) {
        ItemList *next = current->next;
        free(current->data); // Освобождение памяти от данных узла
        free(current); // Освобождение памяти от узла
        current = next;
    }
    free(list); // Освобождение памяти от структуры списка
}

unsigned int listLength(GenericList *list)
{
    // TODO - имплементировать
    if (!list) { // O(1)
        return 0; // O(1)
    }
    ItemList *current = list->head; // O(1)
    unsigned int length = 0; // O(1)
    while (current) { // O(N)
        length++; // O(N) * O(1)
        current = current->next; // O(N) * O(1)
    }
    return length; // O(1)
}
/*
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация оптимальна. Необходимо выполнить обход всех элементов, чтобы определить его размер.
*/
