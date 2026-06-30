// реализовать тесты для вектора
#include "generic.h"
#include <assert.h>

int main () {
    // Базовые операции с Vector

    // Создание вектора
    Vector *vector = createVector(sizeof(int));
    if (!vector) {
        printf("Failed to create vector.\n");
        return 1;
    }
    int value1 = 2;
    int value2 = 3;
    int value3 = 4;
    appendVectorItem(vector, &value1);
    appendVectorItem(vector, &value2);
    appendVectorItem(vector, &value3);
    // Проверка, что элементы добавлены
    printf("Vector size after appends: %zu\n", vector->size);
    // Получение и проверка элементов
    for (size_t i = 0; i < vector->size; i++) {
        int *val = (int *)getVectorItem(vector, i);
        printf("Element at index %zu: %d\n", i, *val);
        assert(*val == ((int *)vector->data)[i]);
    }
    
    // Поиск элементов
    int search_val = 3;
    printf("Index of value %d: %ld (Expected: 1)\n", search_val, findVectorItem(vector, &search_val, intEquals));
    int not_exist_val = 99; // Несуществующее значение
    printf("Index of value %d: %ld (Expected: -1)\n", not_exist_val, findVectorItem(vector, &not_exist_val, intEquals));
    assert(findVectorItem(vector, &not_exist_val, intEquals) == -1);
    // Замена элемента
    int new_value = 10;
    setVectorItem(vector, 1, &new_value);
    int *replaced_val = (int *)getVectorItem(vector, 1);
    printf("Element at index 1 after set: %d\n", *replaced_val);
    assert(*replaced_val == new_value);
    // Удаление элемента
    int *popped_val = (int *)popVectorItem(vector, 0);
    printf("Popped value: %d\n", *popped_val);
    free(popped_val);
    printf("Vector size after pop: %zu\n", vector->size);
    assert(vector->size == 2);
    // Удаление вектора
    vectorFree(vector);

    // Другие типы данных 

    // Создание вектора строк
    Vector *str_vector = createVector(sizeof(char *));
    char *str1 = "hello";
    char *str2 = "world";
    appendVectorItem(str_vector, &str1);
    appendVectorItem(str_vector, &str2);
    // Получение и проверка строк
    for (size_t i = 0; i < str_vector->size; i++) {
        char **str = (char **)getVectorItem(str_vector, i);
        printf("String at index %zu: %s\n", i, *str);
    }
    assert(strcmp(*(char **)getVectorItem(str_vector, 0), "hello") == 0);
    assert(strcmp(*(char **)getVectorItem(str_vector, 1), "world") == 0);
    // Поиск строки
    char *search_str = "world";
    printf("Index of string '%s': %ld (Expected: 1)\n", search_str, findVectorItem(str_vector, &search_str, stringEquals));
    assert(findVectorItem(str_vector, &search_str, stringEquals) == 1);
    // Поиск несуществующей строки
    char *search_str_not_exist = "invalid search";
    printf("Index of string '%s': %ld (Expected: -1)\n", search_str_not_exist, findVectorItem(str_vector, &search_str_not_exist, stringEquals));
    assert(findVectorItem(str_vector, &search_str_not_exist, stringEquals) == -1);
    // Удаление строки
    char *val_to_remove_str = "hello";
    long int index = findVectorItem(str_vector, &val_to_remove_str, stringEquals);
    char **found_str = (char **)popVectorItem(str_vector, index);
    printf("Found string: '%s' (Expected: 'hello')\n", *found_str);
    assert(strcmp(*found_str, "hello") == 0);
    free(found_str);
    // Проверка удаления
    printf("String vector size after pop: %zu\n", str_vector->size);
    assert(str_vector->size == 1);
    vectorFree(str_vector);

    // Создание вектора с float
    Vector *float_vector = createVector(sizeof(float));
    float f1 = 1.1f;
    float f2 = 2.2f;
    float f3 = 3.3f;
    appendVectorItem(float_vector, &f1);
    appendVectorItem(float_vector, &f2);
    appendVectorItem(float_vector, &f3);
    // Поиск элемента
    float search_float = 2.2f;
    printf("Index of float %.1f: %ld (Expected: 1)\n", search_float, findVectorItem(float_vector, &search_float, floatEquals));
    assert(findVectorItem(float_vector, &search_float, floatEquals) == 1);
    // Поиск несуществующего элемента
    float search_float_not_exist = 9.9f;
    printf("Index of float %.1f: %ld (Expected: -1)\n", search_float_not_exist, findVectorItem(float_vector, &search_float_not_exist, floatEquals));
    assert(findVectorItem(float_vector, &search_float_not_exist, floatEquals) == -1);
    // Удаление элемента
    float val_to_remove_float = 2.2f;
    index = findVectorItem(float_vector, &val_to_remove_float, floatEquals);
    float *found_float = (float *)popVectorItem(float_vector, index);
    printf("Found float: %.1f (Expected: 2.2)\n", *found_float);
    assert(*found_float == 2.2f);
    free(found_float);
    // Проверка удаления
    printf("Float vector size after pop: %zu\n", float_vector->size);
    assert(float_vector->size == 2);
    vectorFree(float_vector);

    //Граничные случаи - пустые структуры, неверные указатели
    Vector *null_vector = NULL;
    // Получение элемента из пустого вектора
    void *null_get = getVectorItem(null_vector, 0);
    printf("Get from NULL vector: %p (Expected: NULL)\n", null_get);
    assert(null_get == NULL);
    // Поиск в пустом векторе
    long int null_find_index = findVectorItem(null_vector, &value1, intEquals);
    printf("Index in NULL vector: %ld (Expected: -1)\n", null_find_index);
    assert(null_find_index == -1);
    // Попытка удаления из пустого вектора
    void *popped_from_null = popVectorItem(null_vector, 0);
    printf("Popped from NULL vector: %p (Expected: NULL)\n", popped_from_null);
    assert(popped_from_null == NULL);
    vectorFree(null_vector);
    // Удаление пустого вектора
    Vector *empty_vector = createVector(sizeof(int));
    printf("Empty vector size: %zu (Expected: 0)\n", empty_vector->size);
    assert(empty_vector->size == 0);
    vectorFree(empty_vector);
    //Выход за границы индексов
    Vector *range_vector = createVector(sizeof(int));
    appendVectorItem(range_vector, &value1);
    // Попытка получения по недопустимому индексу
    void *out_of_range_get = getVectorItem(range_vector, 4);
    printf("Get out of range: %p (Expected: NULL)\n", out_of_range_get);
    assert(out_of_range_get == NULL);
    // Попытка поиска несуществующего элемента
    int out_of_range_search = 10;
    long int out_of_range_index = findVectorItem(range_vector, &out_of_range_search, intEquals);
    printf("Index of non-existing value %d: %ld (Expected: -1)\n", out_of_range_search, out_of_range_index);
    assert(out_of_range_index == -1);
    // Попытка удаления по недопустимому индексу
    void *popped_out_of_range = popVectorItem(range_vector, 5);
    printf("Popped out of range: %p (Expected: NULL)\n", popped_out_of_range);
    assert(popped_out_of_range == NULL);
    // Удаление единственного элемента по допустимому индексу
    int *found_range = (int *)popVectorItem(range_vector, 0);
    printf("Found value in range vector: %d (Expected: 2)\n", *found_range);
    assert(*found_range == 2);
    free(found_range);
    printf("Range vector size after pop: %zu (Expected: 0)\n", range_vector->size);
    assert(range_vector->size == 0);
    vectorFree(range_vector);

    // Нагрузочные тесты
    Vector *large_vector = createVector(sizeof(int));
    const size_t large_size = 100000;
    for (size_t i = 0; i < large_size; i++) {
        int val = (int)i;
        appendVectorItem(large_vector, &val);
    }
    printf("Large vector size after appends: %zu (Expected: %zu)\n", large_vector->size, large_size);
    assert(large_vector->size == large_size);
    vectorFree(large_vector);
    Vector *large_vector2 = createVector(sizeof(int));
    const size_t large_size2 = 1000000;
    for (size_t i = 0; i < large_size2; i++) {
        int val = (int)i;
        appendVectorItem(large_vector2, &val);
    }
    printf("Large vector 2 size after appends: %zu (Expected: %zu)\n", large_vector2->size, large_size2);
    assert(large_vector2->size == large_size2);
    vectorFree(large_vector2);

    return 0;
}