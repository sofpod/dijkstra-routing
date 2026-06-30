#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "generic.h"

// Вспомогательная функция для изменения размера
static bool needToResize(Vector *vector, bool *increase)
{
    // Проверка необходимости увеличения размера - O(1)
    if (vector->size == vector->capacity) {
        *increase = true;
        return true;
    }
    // Проверка необходимости уменьшения размера - O(1)
    if (vector->size < vector->capacity / 4) {
        *increase = false;
        return true;
    }
    return false;
}
/*
Оценка сверху: O(1)
Точная оценка: Θ(1)
Оценка снизу: Ω(1)

Реализация оптимальна.
*/

// Определяем увеличивать размер или уменьшать
static int resize(Vector *vector, bool increase)
{
    // TODO - имплементировать
    size_t new_capacity;
    if (increase) {
        new_capacity = vector->capacity * 2;
    } else {
        new_capacity = vector->capacity / 2;
        if (new_capacity < MIN_SIZE) {
            new_capacity = MIN_SIZE; // Уменьшение не ниже минимального размера
        }
    }
    void *new_data = realloc(vector->data, new_capacity * vector->elem_size);
    if (!new_data) {
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для изменения размера
        return -1;
    }
    vector->data = new_data;
    vector->capacity = new_capacity;
    return 0;
}

Vector *createVector(size_t elem_size)
{
    // TODO - имплементировать
    // Проверка корректности размера элемента
    if (elem_size == 0) {
        return NULL; // Нулевой размер вектора 
    }
    // Выделение памяти под Vector
    Vector *vector = malloc(sizeof(Vector));
    if (!vector) {
        printf("Memory allocation failed\n"); // Ошибка выделения памяти
        return NULL;
    }
    // Выделение памяти для начальных данных
    vector->data = malloc(MIN_SIZE * elem_size);
    if (!vector->data) {
        free(vector);
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для данных
        return NULL;
    }
    vector->elem_size = elem_size;
    vector->size = 0;
    vector->capacity = MIN_SIZE;
    return vector; // Указатель на созданный вектор
}

int appendVectorItem(Vector *vector, void *el)
{
    // TODO - имплементировать
    if (!vector || !el) { // O(1)
        return -1; // Неверный указатель - O(1)
    }
    // Проверка необходимости изменения размера - O(1)
    bool increase = false; // O(1)
    if (needToResize(vector, &increase)) { // O(1)
        // resize: O(N) в худшем случае (при перевыделении памяти и копировании N элементов).
        //         O(1) в среднем
        resize(vector, increase);
        if (resize(vector, increase) != 0) {
            return -1; // Ошибка изменения размера - O(1)
        }
    }
    // Вычисление адреса для нового элемента
    // O(1) - Арифметические операции (умножение, сложение) и приведение типов.
    void *target = (char *)vector->data + (vector->size * vector->elem_size);
    // Копирование элемента в конец вектора и обновление размера
    // O(1) - Копирование данных размером elem_size = const
    memcpy(target, el, vector->elem_size);
    vector->size++; // O(1)
    return 0; // O(1)
}
/*
Оценка сверху: O(N)
Точная оценка: Θ(1)
Оценка снизу: Ω(1)

Реализация является оптимальной. Сложность O(N) возникает только в худшем 
случае при вызове resize. В среднем, благодаря стратегии удвоения емкости, 
операция добавления имеет константную стоимость Θ(1).
*/

void *getVectorItem(Vector *vector, size_t index)
{
    // TODO - имплементировать
    if (!vector || vector->size == 0 || !vector->data) { //O(1)
        return NULL; // Вектор пуст или неверный указатель - O(1)
    }
    if (index >= vector->size) { // O(1)
        return NULL; // Индекс вне допустимого диапазона - O(1)
    }
    // Вычисление адреса элемента по индексу
    // O(1) - Арифметические операции (умножение, сложение) и приведение типов.
    void *item = (char *)vector->data + (index * vector->elem_size);
    // Возвращаем указатель на элемент - O(1)
    return item;

}
/*
Оценка сверху: O(1)
Точная оценка: Θ(1)
Оценка снизу: Ω(1)

Реализация является оптимальной. Доступ к элементу по индексу в векторе всегда занимает 
константное время, так как адрес элемента вычисляется через формулу.
*/

int setVectorItem(Vector *vector, size_t index, void *value)
{
    // TODO - имплементировать
    if (!vector || !value || !vector->data) { // O(1)
        return -1; // Ошибка: неверный указатель - O(1)
    }
    if (index >= vector->size) { // O(1)
        return -1; // Ошибка: индекс вне допустимого диапазона - O(1)
    }
    // Вычисление адреса элемента для замены по индексу
    // O(1) - Арифметические операции (умножение, сложение) и приведение типов.
    void *destination = (char *)vector->data + (index * vector->elem_size);
    // Копирование новых данных в указанный индекс
    memcpy(destination, value, vector->elem_size); // O(1)
    // Успешная замена
    return 0; // O(1)
}
/*
Оценка сверху: O(1)
Точная оценка: Θ(1)
Оценка снизу: Ω(1)

Реализация является оптимальной. Требуется только вычисление адреса 
и копирование данных, которые не зависят от размера вектора.
*/

void *popVectorItem(Vector *vector, size_t index)
{
    // TODO - имплементировать
    if (!vector || vector->size == 0 || !vector->data) { // O(1)
        return NULL; // Вектор пуст или неверный указатель - O(1)
    }
    if (index >= vector->size) { // O(1)
        return NULL; // Индекс вне допустимого диапазона - O(1)
    }
    // Вычисление адреса элемента для удаления по индексу
    // O(1) - Арифметические операции (умножение, сложение) и приведение типов.
    void *source = (char *)vector->data + (index * vector->elem_size);
    // Выделение памяти для копии удаляемого элемента
    void *data_copy = malloc(vector->elem_size); // O(1)
    if (!data_copy) {
        printf("Memory allocation failed\n"); // Ошибка выделения памяти для копии удаляемого элемента - O(1)
        return NULL; // O(1)
    }
    // Копирование данных удаляемого элемента в новый блок памяти
    // O(1) - Копирование elem_size байт
    memcpy(data_copy, source, vector->elem_size);
    // Сдвиг элементов после удаляемого влево на одну позицию
    size_t elements_to_move = vector->size - index - 1; // O(1) - Вычисление
    // В худшем случае (index = 0) elements_to_move ≈ N.
    if (elements_to_move > 0) { // O(1)
        void *dest = (char *)source;
        void *src = (char *)source + vector->elem_size;
        // Сложность O(elements_to_move) -> O(N) в худшем и среднем случае.
        memmove(dest, src, elements_to_move * vector->elem_size); // O(N)
    }
    // Уменьшение размера вектора на 1
    vector->size--; // O(1)
    // Проверка необходимости изменения размера
    bool increase = false; // O(1) 
    if (needToResize(vector, &increase)) { // O(1)
        // resize: O(N) в худшем случае, но O(1) тк происходит редко
        resize(vector, increase);
    }
    // Возвращаем указатель на копию удалённого элемента
    return data_copy; // O(1)
}
/*
Пусть N — текущий размер вектора.
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация является оптимальной. Сложность определяется операцией сдвига (memmove), которая 
в худшем случае (удаление первого элемента) требует перемещения N-1 элементов.
*/

long int findVectorItem(Vector *vector, void *value, EqualsFunc cmp)
{
    // TODO - имплементировать
    if (!vector || vector->size == 0 || !vector->data || !value) { // O(1)
        return -1; // Вектор пуст или неверный указатель - O(1)
    }
    // Цикл выполняется N раз (i = 0 до N-1) в худшем случае.
    for (size_t i = 0; i < vector->size; i++) { // O(N)
        // O(N) * O(1) - Арифметические операции (умножение, сложение) и приведение типов.
        void *current_item = (char *)vector->data + (i * vector->elem_size);
        if (memcmp(current_item, value, vector->elem_size) == 0) { // O(N) * O(1)
                return (long int)i; // O(N) * O(1)
            }
    }
    return -1; // Элемент не найден - O(1)
}
/*
Оценка сверху: O(N)
Точная оценка: Θ(N)
Оценка снизу: Ω(1)

Реализация является оптимальной. Поскольку вектор не отсортирован, 
поиск требует перебора всех элементов в худшем случае. 
*/

int vectorFree(Vector *vector)
{
    // TODO - имплементировать
    if (!vector) {
        return -1; // Неверный указатель
    }
    // Освобождение памяти от данных
    if (vector->data) {
        free(vector->data);
    }
    // Освобождение памяти от структуры вектора
    free(vector);
    return 0;
}

