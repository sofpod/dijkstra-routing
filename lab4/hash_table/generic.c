#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "../../lab3/vector/generic.h"
#include "generic.h"

int HashInt(const void *key)
{
    // TODO: реализовать
    int val = *(const int *)key;
    return abs(val);
}

int HashString(const void *key)
{
    // TODO: реализовать
    char *str = (char *)key;
    unsigned long hash = 5381; 
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; 
    }
    return (int)(hash % INT_MAX);
}

int HashLongLong(const void *key) {
    long long id = *(const long long*)key;
    return (int)(id ^ (id >> 32));
}

HashTable *createHashTable(size_t key_size, size_t val_size)
{
    // TODO: реализовать
    if (key_size == 0 || val_size == 0) {
        return NULL;
    }
    HashTable *table = malloc(sizeof(HashTable));
    if (!table) {
        return NULL; // Ошибка выделения памяти
    }
    table->key_size = key_size;
    table->val_size = val_size;
    table->size = 0;
    table->capacity = TABLE_MIN_SIZE;
    size_t slot_size = 1 + key_size + val_size;
    Vector *vec = createVector(slot_size);
    if (!vec) {
        free(table);
        return NULL;
    }
    size_t total_bytes = table->capacity * slot_size;
    void *new_data = realloc(vec->data, total_bytes);
    if (!new_data) {
        vectorFree(vec); 
        free(table);
        return NULL;
    }
    vec->data = new_data;
    vec->capacity = table->capacity;
    vec->size = table->capacity;
    for (size_t i = 0; i < vec->size; i++) {
        unsigned char *slot = (unsigned char *)vec->data + i * slot_size;
        slot[0] = SLOT_EMPTY; 
    }
    table->values = vec;
    return table;
}

void setItemHashTable(HashTable *table, void *key, void *data, HashFunc hash, CmpFunc cmp)
{
    // TODO: реализовать
    if (!table || !key || !data || !hash || !cmp) {
        return;
    }
    if ((double)table->size / table->capacity >= 0.5) {
        rehashHashTable(table, hash, cmp); 
    }
    size_t index = hash(key) % table->capacity;
    size_t capacity = table->capacity;
    size_t current_index;
    long int first_available_index = -1;
    for (size_t i = 0; i < capacity; i++) {
        current_index = (index + i) % capacity;
        void *current_slot = getVectorItem(table->values, current_index);
        unsigned char *status = (unsigned char *)current_slot;
        if (*status == SLOT_EMPTY) {
            if (first_available_index == -1) {
                first_available_index = (long int)current_index;
        }
        break;
    }
    if (*status == SLOT_OCCUPIED){
        void *current_key = (char *)current_slot + 1;
        if (cmp(current_key, key) == 0) {
            void *value_ptr = (char *)current_slot + 1 + table->key_size;
            memcpy(value_ptr, data, table->val_size);
            return;
        }
    }
    if (*status == SLOT_DELETED && first_available_index == -1) {
            first_available_index = (long int)current_index;
        }
    }
    if (first_available_index != -1) {
        size_t insert_index = (size_t)first_available_index;
        void *insert_slot = getVectorItem(table->values, insert_index);
        char *status_ptr = (char *)insert_slot;
        *status_ptr = SLOT_OCCUPIED;
        void *key_ptr = (char *)insert_slot + 1;
        memcpy(key_ptr, key, table->key_size);
        void *value_ptr = (char *)insert_slot + 1 + table->key_size;
        memcpy(value_ptr, data, table->val_size);
        table->size++;
    }
}

void rehashHashTable(HashTable *table, HashFunc hash, CmpFunc cmp)
{
    // TODO: реализовать
    if (!table || !hash || !cmp) {
        return;
    }
    size_t old_capacity = table->capacity;
    size_t new_capacity = old_capacity * 2;
    Vector *new_values = createVector(1 + table->key_size + table->val_size);
    if (!new_values) {
        return; // Ошибка выделения памяти
    }
    size_t total = new_capacity * (1 + table->key_size + table->val_size);
    void *new_data = realloc(new_values->data, total);
    if (!new_data) {
        vectorFree(new_values);
        return; // Ошибка выделения памяти
    }
    new_values->data = new_data;
    new_values->capacity = new_capacity;
    new_values->size = new_capacity;
    for (size_t i = 0; i < new_values->size; i++){
        void *slot = getVectorItem(new_values, i);
        char *status = (char *)slot;
        *status = SLOT_EMPTY;
    }
    Vector *old_values = table->values;
    table->values = new_values;
    table->capacity = new_capacity;
    table->size = 0;
    for (size_t i = 0; i < old_capacity; i++) {
        void *slot = getVectorItem(old_values, i);
        char *status = (char *)slot;
        if (*status == SLOT_OCCUPIED) {
            void *key_ptr = (char *)slot + 1;
            void *value_ptr = (char *)slot + 1 + table->key_size;
            setItemHashTable(table, key_ptr, value_ptr, hash, cmp);
        }
    }
    vectorFree(old_values);
}

void *getItemHashTable(HashTable *table, void *key, HashFunc hash, CmpFunc cmp)
{
    // TODO: реализовать
    if (!table || !key || !hash || !cmp) {
        return NULL;
    }
    size_t index = hash(key) % table->capacity;
    size_t capacity = table->capacity;
    size_t current_index;
    for (size_t i = 0; i < capacity; i++) {
        current_index = (index + i) % capacity;
        void *current_slot = getVectorItem(table->values, current_index);
        unsigned char *status = (unsigned char *)current_slot;
        if (*status == SLOT_EMPTY) {
            return NULL; // Элемент не найден
        }
        if (*status == SLOT_OCCUPIED) {
            void *current_key = (char *)current_slot + 1;
            if (cmp(current_key, key) == 0) {
                void *value_ptr = (char *)current_slot + 1 + table->key_size;
                return value_ptr;
            }
        }
    }
    return NULL; // Элемент не найден
}

void *popItemHashTable(HashTable *table, void *key, HashFunc hash, CmpFunc cmp)
{
    // TODO: реализовать
    if (!table || !key || !hash || !cmp) {
        return NULL;
    }
    size_t index = hash(key) % table->capacity;
    size_t capacity = table->capacity;
    size_t current_index;
    for (size_t i = 0; i < capacity; i++) {
        current_index = (index + i) % capacity;
        void *current_slot = getVectorItem(table->values, current_index);
        unsigned char *status = (unsigned char *)current_slot;
        if (*status == SLOT_EMPTY) {
            return NULL; // Элемент не найден
        }
        if (*status == SLOT_OCCUPIED) {
            void *current_key = (char *)current_slot + 1;
            if (cmp(current_key, key) == 0) {
                void *value_ptr = (char *)current_slot + 1 + table->key_size;
                void *value_copy = malloc(table->val_size);
                if (!value_copy) {
                    return NULL; // Ошибка выделения памяти
                }
                memcpy(value_copy, value_ptr, table->val_size);
                *status = SLOT_DELETED; 
                table->size--;
                return value_copy;
            }
        }
    }
    return NULL; // Элемент не найден
}

unsigned long int getCollisionCount(HashTable *table, HashFunc hash)
{
    // TODO: реализовать
    if (!table || !hash) {
        return 0;
    }
    unsigned long int collision_count = 0;
    size_t capacity = table->capacity;
    for (size_t i = 0; i < capacity; i++) {
        void *current_slot = getVectorItem(table->values, i);
        char *status = (char *)current_slot;
        if (*status == SLOT_OCCUPIED) {
            void *current_key = (char *)current_slot + 1;
            size_t ideal_index = hash(current_key) % capacity;
            if (ideal_index != i) {
                collision_count++;
            }
        }
    }
    return collision_count;
}

void freeHashTable(HashTable *table)
{
    // TODO: реализовать
    if (!table) {
        return;
    }
    vectorFree(table->values);
    free(table);
}