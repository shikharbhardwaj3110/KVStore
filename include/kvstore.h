#ifndef KVSTORE_H
#define KVSTORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 1024

// KV PAIR
typedef struct Entry {
    char *key;
    char *value;
    struct Entry *next;  
} Entry;

// HASHTABLE
typedef struct HashTable {
    // Each bucket is a ptr to first element in the list
    Entry *buckets[TABLE_SIZE];  
    void *userdata;   // Persistenc/fsync permissions
} HashTable;

// Core KV store functions
HashTable *kv_create();
void kv_free(HashTable *table);
HashTable* create_table();
void kv_insert(HashTable *table, const char *key, const char *value);
char *kv_get(HashTable *table, const char *key);
void kv_delete(HashTable *table, const char *key);
void print_table(HashTable *table);

#endif
