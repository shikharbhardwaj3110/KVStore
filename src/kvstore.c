#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvstore.h"
#include "hash.h"
#include "aof.h"

// Create a new KV STORE/Hash Table
HashTable *kv_create() {
    HashTable *table = malloc(sizeof(HashTable));
    for (int i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

// Memory Cleanup
void kv_free(HashTable *table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *current = table->buckets[i];
        while (current) {
            Entry *next = current->next;
            free(current->key);
            free(current->value);
            free(current);
            current = next;
        }
    }
    free(table);
}

// Insert KV pair at index 0
void kv_insert(HashTable *table, const char *key, const char *value) {
    unsigned int index = hash(key);
    Entry *current = table->buckets[index];

    while (current) {
        if (strcmp(current->key, key) == 0) {
            free(current->value);
            current->value = strdup(value);

             // AOF logging 
            AOFState *aof = table->userdata;
            if (aof && aof->enabled) {
                char buf[512];
                snprintf(buf, sizeof(buf), "SET %s %s", key, value);
                aof_append(aof, buf);
            }


            return;
        }
        current = current->next;
    }

    Entry *new_entry = malloc(sizeof(Entry));
    new_entry->key = strdup(key);
    new_entry->value = strdup(value);
    new_entry->next = table->buckets[index];
    table->buckets[index] = new_entry;

    // AOF Logging - first entry in the bucket
    AOFState *aof = table->userdata;
    if (aof && aof->enabled) {
        char buf[512];
        snprintf(buf, sizeof(buf), "SET %s %s", key, value);
        aof_append(aof, buf);
    }


}

// Get value for a given key
char *kv_get(HashTable *table, const char *key) {
    unsigned int index = hash(key);
    Entry *current = table->buckets[index];

    while (current) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

// Delete KV pair
void kv_delete(HashTable *table, const char *key) {
    unsigned int index = hash(key);
    Entry *current = table->buckets[index];
    Entry *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL)  {
                // Removing first node in bucket
                table->buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            // AOF Logging
            AOFState *aof = table->userdata;
            if (aof && aof->enabled) {
                char buf[512];
                snprintf(buf, sizeof(buf), "DEL %s", key);
                aof_append(aof, buf);
            }
            free(current->key);
            free(current->value);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}
