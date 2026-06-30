// реализовать тесты для листа
#include "generic.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main() {
    // Базовые операции с GenericList

    // Тестирование создания списка
    GenericList *list = createList(sizeof(int));
    int value1 = 2;
    int value2 = 3;
    int value3 = 4;
    appendItem(list, &value1);
    appendItem(list, &value2);
    appendItem(list, &value3);
    // Проверка, что элементы добавлены
    printf("List length after appends: %u (Expected: 3)\n", listLength(list));
    assert(listLength(list) == 3);
    int search_val = 3;
    // Поиск существующего элемента
    printf("Index of value %d: %d (Expected: 1)\n", search_val, findItem(list, &search_val, intEquals));
    assert(findItem(list, &search_val, intEquals) == 1);
    // Поиск несуществующего элемента
    search_val = 99; // Несуществующее значение
    printf("Index of value %d: %d (Expected: -1)\n", search_val, findItem(list, &search_val, intEquals));
    assert(findItem(list, &search_val, intEquals) == -1);
    // Удаление элементов и проверка значений
    int *found1 = (int *)popItem(list, 0);
    if (found1) {
        int value = *found1;
        int expected_pop_value = 2;
        printf("Popped value: %d (Expected: 2)\n", *found1);
        assert(*found1 == expected_pop_value);
        free(found1);
    }
    // Проверка удаления
    printf("List length after pops: %u (Expected: 2)\n", listLength(list));
    assert(listLength(list) == 2);
    freeList(list);

    // Различные типы данных

    // Создание списка целых чисел
    GenericList *int_list = createList(sizeof(float));
    float f1 = 1.1f;
    float f2 = 2.2f;
    float f3 = 3.3f;
    appendItem(int_list, &f1);
    appendItem(int_list, &f2);
    appendItem(int_list, &f3);
    // Поиск числа
    float search_float = 2.2f;
    printf("Index of float %.1f: %d (Expected: 1)\n", search_float, findItem(int_list, &search_float, floatEquals));
    assert(findItem(int_list, &search_float, floatEquals) == 1);
    // Поиск несуществующего числа
    float search_float_not_exist = 9.9f;
    printf("Index of float %.1f: %d (Expected: -1)\n", search_float_not_exist, findItem(int_list, &search_float_not_exist, floatEquals));
    assert(findItem(int_list, &search_float_not_exist, floatEquals) == -1);
    // Удаление числа
    float val_to_remove_float = 2.2f;
    int index = findItem(int_list, &val_to_remove_float, floatEquals);
    float *found_float = (float *)popItem(int_list, index);
    if (found_float) {
        float value_to_print = *found_float;
        printf("Found float: %.1f (Expected: 2.2)\n", value_to_print);
        assert(*found_float == 2.2f);
        free(found_float);
    }
    // Проверка удаления
    printf("Float list length after pop: %u (Expected: 2)\n", listLength(int_list));
    assert(listLength(int_list) == 2);
    freeList(int_list);
    // Создание списка строк
    GenericList *str_list = createList(sizeof(char *));
    char *str1 = "hello";
    char *str2 = "world";
    appendItem(str_list, &str1);
    appendItem(str_list, &str2);
    // Поиск строки
    char *search_str = "world";
    index = findItem(str_list, &search_str, stringEquals); 
    printf("Index of string '%s': %d (Expected: 1)\n", search_str, index);
    assert(index == 1);
    // Поиск несуществующей строки
    char *search_str_not_exist = "invalid search"; 
    printf("Index of string '%s': %d (Expected: -1)\n", search_str_not_exist, findItem(str_list, &search_str_not_exist, stringEquals));
    assert(findItem(str_list, &search_str_not_exist, stringEquals) == -1);
    // Удаление строки
    char *val_to_remove_str = "hello";
    index = findItem(str_list, &val_to_remove_str, stringEquals);
    char **found_str = (char **)popItem(str_list, index);
    printf("Found string: '%s' (Expected: 'hello')\n", *found_str);
    assert(strcmp(*found_str, "hello") == 0);
    free(found_str);
    // Проверка удаления
    printf("String list length after pop: %u (Expected: 1)\n", listLength(str_list));
    assert(listLength(str_list) == 1);
    freeList(str_list);

    // Граничные случаи
    GenericList *empty_list = createList(sizeof(int));
    int value_test = 10;
    // Длина пустого списка 
    printf("Empty list length: %u (Expected: 0)\n", listLength(empty_list));
    assert(listLength(empty_list) == 0);
    // Поиск в пустом списке
    int not_found_index = findItem(empty_list, &value1, intEquals);
    printf("Index in empty list: %d (Expected: -1)\n", not_found_index);
    assert(not_found_index == -1);
    // Попытка удаления из пустого списка
    void *popped_from_empty = popItem(empty_list, 0);
    printf("Popped from empty list: %p (Expected: NULL)\n", popped_from_empty);
    assert(popped_from_empty == NULL);
    freeList(empty_list);

    // Операции вне диапазона
    GenericList *range_list = createList(sizeof(int));
    appendItem(range_list, &value_test);
    // Попытка удаления по недопустимому индексу
    void *popped_out_of_range = popItem(range_list, 5);
    printf("Popped out of range: %p (Expected: NULL)\n", popped_out_of_range);
    assert(popped_out_of_range == NULL);
    // Удаление единственного элемента по допустимому индексу
    int *found_range = (int *)popItem(range_list, 0);
    printf("Found value in range list: %d (Expected: 10)\n", *found_range);
    assert(*found_range == 10);
    free(found_range);
    printf("Range list length after pop: %u (Expected: 0)\n", listLength(range_list));
    assert(listLength(range_list) == 0);
    freeList(range_list);

    //Пустой указатель
    GenericList *null_list = NULL;
    // Длина NULL списка
    printf("NULL list length: %u (Expected: 0)\n", listLength(null_list));
    assert(listLength(null_list) == 0);
    // Поиск в NULL списке
    int null_find_index = findItem(null_list, &value1, intEquals);
    printf("Index in NULL list: %d (Expected: -1)\n", null_find_index);
    assert(null_find_index == -1);
    // Попытка удаления из NULL списка
    void *popped_from_null = popItem(null_list, 0);
    printf("Popped from NULL list: %p (Expected: NULL)\n", popped_from_null);
    assert(popped_from_null == NULL);
    freeList(null_list);
    
    // Нагрузочные тесты
    GenericList *large_list = createList(sizeof(int));
    const int NUM_ELEMENTS = 100000;
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        appendItem(large_list, &i);
    }
    printf("Large list length: %u (Expected: 100000)\n", listLength(large_list));
    assert(listLength(large_list) == NUM_ELEMENTS);
    freeList(large_list);
}